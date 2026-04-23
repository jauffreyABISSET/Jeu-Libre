#define MAX_LIGHTS 128

Texture2D gTexture : register(t0);
SamplerState gSampler : register(s0);

cbuffer ObjectCB : register(b0)
{
    float4x4 gWorldViewProj;
    float4x4 gWorld;
    float4x4 gWorldInvTranspose;
};

cbuffer MaterialCB : register(b1)
{
    float4 gColor;
    float roughness;
    float metallic;
    float isUI;
    float2 pad;
};

cbuffer DebugCB : register(b3)
{
    int DebugMode; // 0 = normal, 1 = showUV, 2 = showNormal, 3 = forceLightingOn
    float3 pad_debug;
};

// --- Lumières ---
cbuffer LightCB : register(b2)
{
    float4 LightPosRange[MAX_LIGHTS];
    float4 LightColorIntensity[MAX_LIGHTS];
    float4 LightStrengthPad[MAX_LIGHTS];
    float4 LightDirType[MAX_LIGHTS];
    float4 LightSpotAngles[MAX_LIGHTS];

    int LightCount;
    float3 padding;
};

// --- Input vertex ---
struct VSInput
{
    float3 Pos : POSITION;
    float4 Color : COLOR;
    float3 Normal : NORMAL;
    float2 TexCoord : TEXCOORD;
};

// --- Input pixel ---
struct PSInput
{
    float4 Pos : SV_POSITION;
    float3 WorldPos : TEXCOORD0;
    float3 Normal : TEXCOORD1;
    float2 TexCoord : TEXCOORD2;
    float4 Color : COLOR;
};

// --- Particule --- 
struct ParticleVSInput
{
    float3 Pos : POSITION;
    float4 Color : COLOR;
    float2 TexCoord : TEXCOORD0;
    uint InstanceID : SV_InstanceID;
};

// --- Vertex Shader ---
PSInput VS(VSInput input)
{
    PSInput o;

    float4 worldPos = mul(float4(input.Pos, 1), gWorld);
    o.WorldPos = worldPos.xyz;
    o.Normal = normalize(mul((float3x3) gWorldInvTranspose, input.Normal));
    o.Pos = mul(float4(input.Pos, 1), gWorldViewProj);
    o.TexCoord = input.TexCoord;
    o.Color = input.Color;

    return o;
}

float4 PS(PSInput input) : SV_TARGET
{
    float3 normal = normalize(input.Normal);
    
    float4 texSample = gTexture.Sample(gSampler, input.TexCoord);
    float3 texColor = texSample.rgb;
    float texAlpha = texSample.a;

    float3 baseColorNoTex = gColor.rgb * input.Color.rgb;
    float3 baseColorTex = texColor * gColor.rgb * input.Color.rgb;

    const float EPS = 0.001f;
    float3 baseColor = (texAlpha > EPS) ? baseColorTex : baseColorNoTex;

    if (isUI > 0.1f)
        return float4(baseColor, texAlpha * gColor.a * input.Color.a);

    // --- Éclairage ---
    float3 totalLight = 0;
    int count = clamp(LightCount, 0, MAX_LIGHTS);

    for (int i = 0; i < count; i++)
    {
        int lightType = (int) LightDirType[i].w;
        float3 lightColor = LightColorIntensity[i].rgb;
        float intensity = LightColorIntensity[i].w;
        float strength = LightStrengthPad[i].x;
        float rimLightIntensity = LightStrengthPad[i].y;

        float3 L;
        float NdotL = 0;
        float attenuation = 1.0;
        float spotFactor = 1.0;

        if (lightType == 0) // Directionnelle
        {
            float3 lightDir = normalize(LightDirType[i].xyz);
            L = -lightDir;
            NdotL = dot(normal, L);
            if (NdotL <= 0)
                continue;
        }
        else if (lightType == 1) // Point
        {
            float3 lightPos = LightPosRange[i].xyz;
            float range = max(LightPosRange[i].w, 0.001);
            float3 toLight = lightPos - input.WorldPos;
            float dist = length(toLight);
            L = normalize(toLight);
            NdotL = dot(normal, L);
            if (NdotL <= 0)
                continue;
            attenuation = saturate(1.0 - dist / range);
        }
        else if (lightType == 2) // Spot
        {
            float3 lightPos = LightPosRange[i].xyz;
            float range = max(LightPosRange[i].w, 0.001);
            float3 lightDir = normalize(LightDirType[i].xyz);
            float3 toLight = lightPos - input.WorldPos;
            float dist = length(toLight);
            L = normalize(toLight);
            NdotL = dot(normal, L);
            if (NdotL <= 0)
                continue;
            attenuation = saturate(1.0 - dist / range);

            float cosTheta = dot(-L, lightDir);
            float cosInner = LightSpotAngles[i].x;
            float cosOuter = LightSpotAngles[i].y;
            float epsilon = max(cosInner - cosOuter, 0.001);
            spotFactor = saturate((cosTheta - cosOuter) / epsilon);
        }

        float3 diffuse = lightColor * strength * intensity * attenuation * NdotL * spotFactor;
        totalLight += diffuse;
    }

    float3 ambient = 0.15 * baseColor;

    return float4(baseColor * totalLight + ambient, 1);
}

// --- Particule ---
struct Particle
{
    float3 pos;    // 12
    float  pad0;   // 4
    float3 vel;    // 12
    float  pad1;   // 4
    float  lifetime; // 4
    float  size;     // 4
    float2 pad2;     // 8
    float4 color;    // 16
};

StructuredBuffer<Particle> gParticles : register(t16);

cbuffer ParticleDrawCB : register(b0)
{
    float4x4 gParticleViewProj; 
    float2 gScreenSize;
    float2 _pad_;
}

struct VSOutputParticle
{
    float4 Pos : SV_POSITION;
    float4 Color : COLOR;
    float2 UV : TEXCOORD0;
};

VSOutputParticle VS_Particle(uint vertexId : SV_VertexID, uint instanceId : SV_InstanceID)
{
    VSOutputParticle o = (VSOutputParticle)0;

    Particle p = gParticles[instanceId];

    float4 worldPos = float4(p.pos, 1.0f);
    float4 clip = mul(worldPos, gParticleViewProj);

    float w = clip.w;
    float2 ndcCenter = clip.xy / w;

    float halfW = (p.size * 0.5f) / gScreenSize.x;
    float halfH = (p.size * 0.5f) / gScreenSize.y;

    float2 offsets[4] =
    {
        float2(-halfW, -halfH), // BL
        float2(-halfW,  halfH), // TL
        float2( halfW, -halfH), // BR
        float2( halfW,  halfH)  // TR
    };

    float2 uvs[4] = { float2(0,1), float2(0,0), float2(1,1), float2(1,0) };

    uint corner = vertexId % 4u;

    float2 ndcPos = ndcCenter + offsets[corner];

    float4 outClip;
    outClip.xy = ndcPos * w;
    outClip.z = clip.z;
    outClip.w = w;

    o.Pos = outClip;
    o.Color = p.color;
    o.UV = uvs[corner];

    return o;
}

float4 PS_Particle(VSOutputParticle input) : SV_TARGET
{
    float2 uv = input.UV * 2.0f - 1.0f;
    float r2 = dot(uv, uv);
    if (r2 > 1.0f)
        discard;

    float nz = sqrt(saturate(1.0f - r2));
    float3 n = float3(uv.x, uv.y, nz);

    float3 lightDir = normalize(float3(1, 1.f, 1.f));
    float diff = saturate(dot(n, lightDir) * 0.9f + 0.1f);

    float edge = saturate(1.0f - (r2 - 0.9f) * 10.0f);
    float alpha = input.Color.a * edge;

    float3 col = input.Color.rgb * diff;
    return float4(col, alpha);
}

cbuffer SimParams : register(b0)
{
    float dtCS;
    uint countCS;
    uint _pad0;
    uint _pad1;
};

RWStructuredBuffer<Particle> gParticlesUAV : register(u0);

[numthreads(256, 1, 1)]
void CSMain(uint3 dispatchThreadId : SV_DispatchThreadID)
{
    uint idx = dispatchThreadId.x;
    if (idx >= countCS) return;

    Particle p = gParticlesUAV[idx];

    p.pos += p.vel * dtCS;
    p.lifetime -= dtCS;

    if (p.lifetime <= 0.0f)
    {
        p.size = 0.0f;
        p.color = float4(0.0f, 0.0f, 0.0f, 0.0f);
        p.vel = float3(0.0f, 0.0f, 0.0f);
    }

    gParticlesUAV[idx] = p;
}