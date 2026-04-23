#include "pch.h"
#include "ComponentSprite.h"
#include <cstdio>

ComponentSprite::ComponentSprite(Entity* e) : ComponentMeshRenderer(e)
{

}

ComponentSprite::~ComponentSprite() 
{

}

void ComponentSprite::Init()
{
    if (!GameManager::GetInstance()->GetWindow()) return;

	Material* mat = GetMaterial();
    if (mat == nullptr)
    {
		m_pEntity->AddComponent<ComponentMeshRenderer>();
		mat = GetMaterial();
	}

	bool created = false;
	if (!mat)
	{
		mat = new Material();
		created = true;
	}

	if (mat)
	{
		mat->SetIsUI(true);
		mat->Initialize();
	}

	MaterialConstants constants = {};
	constants.color = { 1,1,1,1 };
	constants.roughness = 0;
	constants.metallic = 0;
	constants.isUI = 1.0f;

	mat->SetConstants(constants);
	if (created)
		SetMaterial(mat);

	ApplyPendingSprite();

	if (m_pEntity)
	{
		XMFLOAT3 pos = m_pEntity->m_transform.GetLocalPosition();
		if (pos.z != 0.0f)
		{
			pos.z = 0.0f;
			m_pEntity->m_transform.SetPosition(pos);
		}
	}
}

void ComponentSprite::SetSprite(std::string spriteName)
{
    m_spriteName = spriteName;
    m_pendingSpriteName = spriteName;

    Sprite* sprite = SpriteManager::Get().GetSprite(spriteName);
    if (!sprite)
    {
        return;
    }

    SetSprite(sprite);
}

void ComponentSprite::Serialize(nlohmann::json& j) const
{
	//j["type"] = "Sprite";
	//j["texture"] = m_sprite->GetTexture()->GetTexture()->GetName();
	//j["transform"] = {
	//	m_transform.position.x, m_transform.position.y, m_transform.position.z,
	//	m_transform.rotation.x, m_transform.rotation.y, m_transform.rotation.z,
	//	m_transform.scale.x, m_transform.scale.y, m_transform.scale.z
	//};
}

void ComponentSprite::Deserialize(const nlohmann::json& j)
{
	//if (j.contains("texture") && j["texture"].is_string()) {
	//	std::string texName = j["texture"].get<std::string>();
	//	m_texture = Texture::GetTexture(texName);
	//}
	//if (j.contains("transform") && j["transform"].is_array() && j["transform"].size() == 9) {
	//	m_transform.position = XMFLOAT3(j["transform"][0].get<float>(), j["transform"][1].get<float>(), j["transform"][2].get<float>());
	//	m_transform.rotation = XMFLOAT3(j["transform"][3].get<float>(), j["transform"][4].get<float>(), j["transform"][5].get<float>());
	//	m_transform.scale = XMFLOAT3(j["transform"][6].get<float>(), j["transform"][7].get<float>(), j["transform"][8].get<float>());
	//}
}

XMFLOAT2 ComponentSprite::GetSpritePixelSize() const
{
    if (!m_sprite)
        return DirectX::XMFLOAT2(0.0f, 0.0f);

    int gw = m_sprite->GetGlyphWidth();
    int gh = m_sprite->GetGlyphHeight();
    if (gw > 0 && gh > 0)
        return DirectX::XMFLOAT2(static_cast<float>(gw), static_cast<float>(gh));

    if (m_sprite->GetTexture())
        return DirectX::XMFLOAT2(
            static_cast<float>(m_sprite->GetTexture()->GetWidth()),
            static_cast<float>(m_sprite->GetTexture()->GetHeight())
        );

    return DirectX::XMFLOAT2(0.0f, 0.0f);
}

void ComponentSprite::PlayAnimation(float frameDuration, bool loop)
{
    if (!m_sprite) {
        OutputDebugStringA("ComponentSprite::PlayAnimation - no sprite\n");
        return;
    }
    if (!m_sprite->GetTexture()) {
        OutputDebugStringA("ComponentSprite::PlayAnimation - sprite has no texture\n");
        return;
    }

    m_isPlayingAnimation = true;
    m_animationFrameDuration = frameDuration;
    m_animationTime = 0.0f;

    frameCount = m_sprite->GetColumns() * m_sprite->GetRows();
    if (frameCount <= 0)
    {
        m_isPlayingAnimation = false;
        OutputDebugStringA("ComponentSprite::PlayAnimation - invalid frameCount\n");
        return;
    }

    m_isLooping = loop;
    m_currentFrame = 0;
    SetFrame(0);

    char buf[256];
    std::snprintf(buf, sizeof(buf), "ComponentSprite::PlayAnimation - started frames=%d dur=%.3f loop=%d\n", frameCount, frameDuration, loop ? 1 : 0);
    OutputDebugStringA(buf);
}

void ComponentSprite::Update(float dt)
{
    
}

void ComponentSprite::FixedUpdate(float dt)
{
    if (!m_isPlayingAnimation || !m_sprite)
        return;

    if (m_animationFrameDuration <= 0.0f)
        return;

    m_animationTime += dt;

    int totalFrames = m_sprite->GetColumns() * m_sprite->GetRows();
    if (totalFrames <= 0)
    {
        m_isPlayingAnimation = false;
        m_animationTime = 0.0f;
        return;
    }

    if (m_animationMaxTime > 0.0f && m_animationTime >= m_animationMaxTime)
    {
        m_isPlayingAnimation = false;
        m_animationMaxTime = -1.0f;
    }

    int currentFrame = static_cast<int>(m_animationTime / m_animationFrameDuration);

    if (m_isLooping)
    {
        currentFrame = currentFrame % totalFrames;
        SetFrame(currentFrame);
    }
    else
    {
        if (currentFrame >= totalFrames)
        {
            currentFrame = totalFrames - 1;
            SetFrame(currentFrame);
            m_isPlayingAnimation = false;
            m_animationTime = 0.0f;
            OutputDebugStringA("ComponentSprite::Update - animation ended (non-loop)\n");
        }
        else
        {
            SetFrame(currentFrame);
        }
    }

    char buf[128];
    std::snprintf(buf, sizeof(buf), "ComponentSprite::Update dt=%.4f time=%.4f curFrame=%d/%d playing=%d\n",
        dt, m_animationTime, m_currentFrame, totalFrames, m_isPlayingAnimation ? 1 : 0);
    OutputDebugStringA(buf);
}

std::unique_ptr<Component> ComponentSprite::Clone() const
{
    return std::make_unique<ComponentSprite>(*this);
}

ComponentType* ComponentSprite::GetTag()
{
	m_type = ComponentType::Sprite;
	return &m_type;
}

void ComponentSprite::SetSprite(Sprite* sprite)
{
    m_sprite = sprite;
    if (!sprite) {
        m_spriteName.clear();
        return;
    }

    if (m_sprite && m_sprite->GetTexture())
    {
        Texture* tex = m_sprite->GetTexture();
        if (tex)
        {
            if (auto mr = m_pEntity ? m_pEntity->GetComponent<ComponentMeshRenderer>() : nullptr)
            {
                if (!mr->GetMaterial())
                {
                    Material* spriteMat = new Material();
                    spriteMat->SetIsUI(true);
                    mr->SetMaterial(spriteMat);
                }

                mr->SetTexture(tex);

                if (auto mat = mr->GetMaterial())
                {
                    mat->SetIsUI(true);
                    mat->Initialize();
                }
            }

            if (!m_cachedGeometry)
            {
                uint32_t indices[] = { 0,1,2, 1,3,2 };

                m_cachedGeometry = GeometryFactory::CreateCustom(
                    m_cpuQuadVertices.data(),
                    static_cast<uint32_t>(m_cpuQuadVertices.size()),
                    indices,
                    6,
                    false,
                    true);

                SetGeometry(m_cachedGeometry);
            }
            else
            {
                m_cachedGeometry->UpdateVertices(m_cpuQuadVertices.data(), static_cast<uint32_t>(m_cpuQuadVertices.size()));
            }

            if (auto mr = m_pEntity ? m_pEntity->GetComponent<ComponentMeshRenderer>() : nullptr)
            {
                mr->SetTexture(tex);
                if (auto mat = mr->GetMaterial())
                {
                    mat->SetIsUI(true);
                    mat->Initialize();
                }
            }
        }

        SetFrame(0);
    }
}

void ComponentSprite::ApplyPendingSprite()
{
    if (m_pendingSpriteName.empty())
        return;

    Sprite* sprite = SpriteManager::Get().GetSprite(m_pendingSpriteName);
    if (!sprite)
    {
        return;
    }

    SetSprite(sprite);
    m_pendingSpriteName.clear();
}

void ComponentSprite::SetFrame(int frameIndex)
{
    if (!m_sprite)
        return;

    int total = m_sprite->GetRows() * m_sprite->GetColumns();
    if (total <= 0)
        return;

    int idx = frameIndex % total;
    if (idx < 0) idx += total;

    if (m_currentFrame == idx)
    {
        // unchanged
        return;
    }

    m_currentFrame = idx;

    if (m_sprite && m_sprite->GetTexture() && m_cachedGeometry)
    {
        UVRect uv = m_sprite->GetFrameUV(m_currentFrame);

        char buf[256];
        std::snprintf(buf, sizeof(buf), "ComponentSprite::SetFrame - frame=%d uv=(%.4f,%.4f)-(%.4f,%.4f)\n",
                      m_currentFrame, uv.u0, uv.v0, uv.u1, uv.v1);
        OutputDebugStringA(buf);

        XMFLOAT3 pos = { 0,0,0 };
        XMFLOAT3 scale = { 1,1,1 };
        if (m_pEntity) 
        {
            pos = m_pEntity->m_transform.GetLocalPosition();
            scale = m_pEntity->m_transform.GetScale();
        }

        float w = 1.0f;
        float h = 1.0f;

        int gw = m_sprite->GetGlyphWidth();
        int gh = m_sprite->GetGlyphHeight();
        if (gw > 0 && gh > 0)
        {
            w = static_cast<float>(gw);
            h = static_cast<float>(gh);
        }
        else
        {
            w = static_cast<float>(m_sprite->GetTexture()->GetWidth());
            h = static_cast<float>(m_sprite->GetTexture()->GetHeight());
        }

        float halfW = w * 0.5f;
        float halfH = h * 0.5f;

        m_cpuQuadVertices[0].position = { -halfW, -halfH, 0.0f }; m_cpuQuadVertices[0].uv = { uv.u0, uv.v0 };
        m_cpuQuadVertices[1].position = {  halfW, -halfH, 0.0f }; m_cpuQuadVertices[1].uv = { uv.u1, uv.v0 };
        m_cpuQuadVertices[2].position = { -halfW,  halfH, 0.0f }; m_cpuQuadVertices[2].uv = { uv.u0, uv.v1 };
        m_cpuQuadVertices[3].position = {  halfW,  halfH, 0.0f }; m_cpuQuadVertices[3].uv = { uv.u1, uv.v1 };

        // Initialiser Color et Normal
        DirectX::XMFLOAT4 whiteColor{ 1.0f, 1.0f, 1.0f, 1.0f };
        DirectX::XMFLOAT3 normalZ{ 0.0f, 0.0f, 1.0f };
        for (int i = 0; i < 4; ++i) {
            m_cpuQuadVertices[i].color = whiteColor;
            m_cpuQuadVertices[i].Normal = normalZ;
        }

        m_cachedGeometry->UpdateVertices(m_cpuQuadVertices.data(), static_cast<uint32_t>(m_cpuQuadVertices.size()));
    }

    // Vérification stride / VBV
    UINT stride = 0;
    if (m_cachedGeometry)
        stride = m_cachedGeometry->m_VBV.StrideInBytes;

    const UINT expectedStride = static_cast<UINT>(sizeof(m_cpuQuadVertices[0]));

    // Initialiser / choisir VBV
    D3D12_VERTEX_BUFFER_VIEW vbv = {};
    if (m_cachedGeometry && m_cachedGeometry->m_VBV.BufferLocation != 0)
    {
        vbv = m_cachedGeometry->m_VBV;
    }
    else
    {
        auto mr_local = m_pEntity ? m_pEntity->GetComponent<ComponentMeshRenderer>() : nullptr;
        Geometry* rendererGeo = mr_local ? mr_local->GetGeometry() : nullptr;
        if (rendererGeo && rendererGeo->m_VBV.BufferLocation != 0)
        {
            vbv = rendererGeo->m_VBV;
        }
        else if (m_pVertexBufferResource && m_pVertexBufferResource->GetGPUVirtualAddress() != 0)
        {
            vbv.BufferLocation = m_pVertexBufferResource->GetGPUVirtualAddress();
            vbv.SizeInBytes = static_cast<UINT>(sizeof(Vertex) * 4);
            vbv.StrideInBytes = static_cast<UINT>(sizeof(Vertex));
        }
    }

    if (vbv.BufferLocation != 0)
    {
        m_vertexBufferView = vbv;
    }
}

void ComponentSprite::SetVertexBufferOffset(SIZE_T offset)
{
    m_vertexBufferView.BufferLocation = offset;
}

void ComponentSprite::UpdateVertexBufferView(ID3D12Resource* sharedVertexBuffer)
{
    if (!sharedVertexBuffer) return;
    m_vertexBufferView.BufferLocation = sharedVertexBuffer->GetGPUVirtualAddress() + m_vertexBufferView.BufferLocation;
    m_vertexBufferView.SizeInBytes = static_cast<UINT>(sizeof(Vertex) * 4);
	m_vertexBufferView.StrideInBytes = static_cast<UINT>(sizeof(Vertex));
}

int ComponentSprite::GetTotalFrames() const
{
    if (!m_sprite) return 0;
    return m_sprite->GetRows() * m_sprite->GetColumns();
}

void ComponentSprite::PlayAnimationForTime(float frameDuration, float maxTime, bool loop)
{
    PlayAnimation(frameDuration, loop);
    m_animationMaxTime = maxTime;
}

void ComponentSprite::PauseAnimation()
{
    m_isPlayingAnimation = false;
}

void ComponentSprite::ResumeAnimation()
{
    if (m_sprite)
        m_isPlayingAnimation = true;
}

bool ComponentSprite::IsAnimationPlaying() const
{
    return m_isPlayingAnimation;
}

void ComponentSprite::JumpToFrame(int frameIndex, bool pause)
{
    if (!m_sprite) return;

    SetFrame(frameIndex);

    m_animationTime = frameIndex * m_animationFrameDuration;

    if (pause)
        m_isPlayingAnimation = false;
}

void ComponentSprite::SetAnimationTimePosition(float time)
{
    if (!m_sprite) return;

    m_animationTime = time;

    int frame = static_cast<int>(m_animationTime / m_animationFrameDuration);
    SetFrame(frame);
}

float ComponentSprite::GetAnimationNormalizedTime() const
{
    float duration = GetAnimationDuration();
    if (duration <= 0) return 0;
    return m_animationTime / duration;
}

float ComponentSprite::GetAnimationDuration() const
{
    return GetTotalFrames() * m_animationFrameDuration;
}