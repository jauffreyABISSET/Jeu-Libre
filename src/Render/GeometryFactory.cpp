#include "pch.h"
#include <mutex>

std::unordered_map<std::string, Geometry*> GeometryFactory::m_geometries;
std::string GeometryFactory::m_name = "GeometryFactory";
std::pair<XMFLOAT3, XMFLOAT3> GeometryFactory::m_boundingBox = { {0.f,0.f,0.f}, {0.f,0.f,0.f} };
static std::unordered_map<std::string, std::vector<MultiPart>> s_multiParts;
static std::mutex s_multiPartsMutex;

GeometryFactory* GeometryFactory::Get()
{
    static GeometryFactory instance;
    return &instance;
}

namespace {

    static void ComputeNormals(Vertex* vertices, size_t vertexCount, const uint32_t* indices, size_t indexCount)
    {
        if (!vertices || !indices) return;

        XMVECTOR center = XMVectorZero();
        for (size_t i = 0; i < vertexCount; ++i)
        {
            center = XMVectorAdd(center, XMLoadFloat3(&vertices[i].position));
        }
        center = XMVectorScale(center, 1.0f / static_cast<float>(vertexCount));
        XMFLOAT3 modelCenter; XMStoreFloat3(&modelCenter, center);

        for (size_t i = 0; i < vertexCount; ++i)
            vertices[i].Normal = { 0.0f, 0.0f, 0.0f };

        for (size_t i = 0; i + 2 < indexCount; i += 3)
        {
            uint32_t i0 = indices[i + 0];
            uint32_t i1 = indices[i + 1];
            uint32_t i2 = indices[i + 2];

            if (i0 >= vertexCount || i1 >= vertexCount || i2 >= vertexCount)
                continue;

            XMVECTOR p0 = XMLoadFloat3(&vertices[i0].position);
            XMVECTOR p1 = XMLoadFloat3(&vertices[i1].position);
            XMVECTOR p2 = XMLoadFloat3(&vertices[i2].position);

            XMVECTOR e1 = XMVectorSubtract(p1, p0);
            XMVECTOR e2 = XMVectorSubtract(p2, p0);
            XMVECTOR fn = XMVector3Cross(e1, e2);

            XMVECTOR fnLen = XMVector3Length(fn);
            float len = XMVectorGetX(fnLen);
            if (len <= 1e-6f) continue;

            XMVECTOR centroid = XMVectorScale(XMVectorAdd(XMVectorAdd(p0, p1), p2), 1.0f / 3.0f);
            XMFLOAT3 fc; XMStoreFloat3(&fc, centroid);

            XMFLOAT3 mc = modelCenter;
            XMFLOAT3 fnf;
            XMStoreFloat3(&fnf, fn);

            XMVECTOR vecToCenter = XMVectorSubtract(centroid, center);
            XMVECTOR vecToCenterLen = XMVector3Length(vecToCenter);
            float vlen = XMVectorGetX(vecToCenterLen);

            if (vlen > 1e-6f)
            {
                float dot = fnf.x * (fc.x - mc.x) + fnf.y * (fc.y - mc.y) + fnf.z * (fc.z - mc.z);
                if (dot < 0.0f)
                {
                    fn = XMVectorNegate(fn);
                    XMStoreFloat3(&fnf, fn);
                }
            }
            else
            {
                float upDot = fnf.y;
                if (upDot < 0.0f)
                {
                    fn = XMVectorNegate(fn);
                    XMStoreFloat3(&fnf, fn);
                }
            }

            fn = XMVector3Normalize(fn);
            XMFLOAT3 f; XMStoreFloat3(&f, fn);

            vertices[i0].Normal.x += f.x; vertices[i0].Normal.y += f.y; vertices[i0].Normal.z += f.z;
            vertices[i1].Normal.x += f.x; vertices[i1].Normal.y += f.y; vertices[i1].Normal.z += f.z;
            vertices[i2].Normal.x += f.x; vertices[i2].Normal.y += f.y; vertices[i2].Normal.z += f.z;
        }

        for (size_t i = 0; i < vertexCount; ++i)
        {
            XMVECTOR n = XMLoadFloat3(&vertices[i].Normal);
            XMVECTOR nlen = XMVector3Length(n);
            float ln = XMVectorGetX(nlen);
            if (ln > 1e-6f)
            {
                n = XMVector3Normalize(n);
                XMFLOAT3 nn; XMStoreFloat3(&nn, n);
                vertices[i].Normal = nn;
            }
            else
            {
                vertices[i].Normal = { 0.0f, 1.0f, 0.0f };
            }
        }
    }

    static XMFLOAT4 ComputePrincipalAxesQuaternion(const std::vector<XMFLOAT3>& points)
    {
        if (points.size() < 3)
            return XMFLOAT4{ 0.f, 0.f, 0.f, 1.f };

        // centroid
        XMFLOAT3 c{ 0.f, 0.f, 0.f };
        for (const auto& p : points) { c.x += p.x; c.y += p.y; c.z += p.z; }
        float invN = 1.0f / static_cast<float>(points.size());
        c.x *= invN; c.y *= invN; c.z *= invN;

        // covariance matrix
        float M[3][3] = { 0 };
        for (const auto& p : points)
        {
            float x = p.x - c.x;
            float y = p.y - c.y;
            float z = p.z - c.z;
            M[0][0] += x * x; M[0][1] += x * y; M[0][2] += x * z;
            M[1][0] += y * x; M[1][1] += y * y; M[1][2] += y * z;
            M[2][0] += z * x; M[2][1] += z * y; M[2][2] += z * z;
        }
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                M[i][j] *= invN;

        auto powerIteration = [&](float A[3][3], XMFLOAT3& outVec, int iter = 40) {
            XMVECTOR v = XMVectorSet(1.f, 0.1f, 0.01f, 0.f);
            v = XMVector3Normalize(v);
            for (int k = 0; k < iter; ++k)
            {
                XMFLOAT3 vv; XMStoreFloat3(&vv, v);
                XMFLOAT3 w{
                    A[0][0] * vv.x + A[0][1] * vv.y + A[0][2] * vv.z,
                    A[1][0] * vv.x + A[1][1] * vv.y + A[1][2] * vv.z,
                    A[2][0] * vv.x + A[2][1] * vv.y + A[2][2] * vv.z
                };
                XMVECTOR wv = XMLoadFloat3(&w);
                float len = XMVectorGetX(XMVector3Length(wv));
                if (len <= 1e-9f) break;
                v = XMVectorScale(wv, 1.0f / len);
            }
            XMFLOAT3 res; XMStoreFloat3(&res, v);
            outVec = res;
        };

        XMFLOAT3 v1{}, v2{};
        powerIteration(M, v1);

        // lambda1
        float lambda1 =
            v1.x * (M[0][0] * v1.x + M[0][1] * v1.y + M[0][2] * v1.z) +
            v1.y * (M[1][0] * v1.x + M[1][1] * v1.y + M[1][2] * v1.z) +
            v1.z * (M[2][0] * v1.x + M[2][1] * v1.y + M[2][2] * v1.z);

        // deflate
        float M2[3][3];
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                M2[i][j] = M[i][j] - lambda1 * ((i==0?v1.x:(i==1?v1.y:v1.z)) * (j==0?v1.x:(j==1?v1.y:v1.z)));

        powerIteration(M2, v2);

        // lambda2
        float lambda2 =
            v2.x * (M[0][0] * v2.x + M[0][1] * v2.y + M[0][2] * v2.z) +
            v2.y * (M[1][0] * v2.x + M[1][1] * v2.y + M[1][2] * v2.z) +
            v2.z * (M[2][0] * v2.x + M[2][1] * v2.y + M[2][2] * v2.z);

        // lambda3 = trace - lambda1 - lambda2
        float trace = M[0][0] + M[1][1] + M[2][2];
        float lambda3 = trace - lambda1 - lambda2;

        // if mesh is nearly symmetric => don't rotate (avoid arbitrary PCA orientation)
        float maxLam = XMMax(lambda1, XMMax(lambda2, lambda3));
        float minLam = XMMin(lambda1, XMMin(lambda2, lambda3));
        if (minLam <= 0.f || maxLam / XMMax(1e-6f, minLam) < 360.f) // threshold tweakable
        {
            return XMFLOAT4{ 0.f, 0.f, 0.f, 1.f };
        }

        // compute orthonormal basis from v1 and v2 (orthonormalize)
        XMVECTOR v1v = XMLoadFloat3(&v1);
        XMVECTOR v2v = XMLoadFloat3(&v2);
        XMVECTOR proj = XMVectorScale(v1v, XMVectorGetX(XMVector3Dot(v2v, v1v)));
        XMVECTOR v2o = XMVector3Normalize(XMVectorSubtract(v2v, proj));
        XMVECTOR v3v = XMVector3Normalize(XMVector3Cross(v1v, v2o));

        // collect axes and lambdas
        struct Ax { float lam; XMVECTOR vec; };
        Ax axes[3] = { {lambda1, v1v}, {lambda2, v2o}, {lambda3, v3v} };

        // choose axis for world up (0,1,0) to reduce mismatch with Blender
        XMVECTOR worldUp = XMVectorSet(0.f, 1.f, 0.f, 0.f);
        int bestUpIdx = 0;
        float bestDot = -1.f;
        for (int i = 0; i < 3; ++i)
        {
            float d = fabsf(XMVectorGetX(XMVector3Dot(axes[i].vec, worldUp)));
            if (d > bestDot) { bestDot = d; bestUpIdx = i; }
        }

        // order axes: we want rows = [X, Y, Z] with Y = bestUp
        XMVECTOR axisY = axes[bestUpIdx].vec;
        // pick remaining axes sorted by lambda descending
        std::vector<int> rem;
        for (int i = 0; i < 3; ++i) if (i != bestUpIdx) rem.push_back(i);
        // ensure rem[0] is the larger eigenvalue among remaining
        if (axes[rem[1]].lam > axes[rem[0]].lam) std::swap(rem[0], rem[1]);

        XMVECTOR axisA = axes[rem[0]].vec;

        XMVECTOR axisX = XMVector3Normalize(XMVector3Cross(axisY, axisA));
        // if axisX degenerate, try cross with other remaining
        if (XMVectorGetX(XMVector3LengthSq(axisX)) < 1e-8f)
        {
            axisX = XMVector3Normalize(XMVector3Cross(axisY, axes[rem[1]].vec));
            if (XMVectorGetX(XMVector3LengthSq(axisX)) < 1e-8f)
            {
                // fallback identity
                return XMFLOAT4{ 0.f, 0.f, 0.f, 1.f };
            }
        }
        XMVECTOR axisZ = XMVector3Normalize(XMVector3Cross(axisX, axisY));

        // ensure axisY points roughly to world up (positive dot)
        if (XMVectorGetX(XMVector3Dot(axisY, worldUp)) < 0.f)
            axisY = XMVectorNegate(axisY);

        // build rotation matrix rows = axisX, axisY, axisZ
        XMFLOAT3 ax, ay, az;
        XMStoreFloat3(&ax, axisX);
        XMStoreFloat3(&ay, axisY);
        XMStoreFloat3(&az, axisZ);

        XMFLOAT4X4 mat;
        mat._11 = ax.x; mat._12 = ax.y; mat._13 = ax.z; mat._14 = 0.f;
        mat._21 = ay.x; mat._22 = ay.y; mat._23 = ay.z; mat._24 = 0.f;
        mat._31 = az.x; mat._32 = az.y; mat._33 = az.z; mat._34 = 0.f;
        mat._41 = 0.f;  mat._42 = 0.f;  mat._43 = 0.f;  mat._44 = 1.f;

        XMMATRIX xmMat = XMLoadFloat4x4(&mat);
        XMVECTOR quat = XMQuaternionRotationMatrix(xmMat);
        XMFLOAT4 outQ; XMStoreFloat4(&outQ, quat);
        return outQ;
    }
}

Geometry* GeometryFactory::GetGeometryByName(const std::string& name)
{
    if (name == "Cube") return GeometryFactory::CreateCube();
    if (name == "Sphere") return GeometryFactory::CreateSphere();
    if (name == "Plane") return GeometryFactory::CreatePlane();
    if (name == "Cylinder") return GeometryFactory::CreateCylinder();
    return nullptr;
}

Geometry* GeometryFactory::CreateCube(MaterialConstants constanMat)
{
    Geometry* geo = new Geometry();

    float size = 1.0f;

    geo->SetName("Cube");

    Vertex vertices[] =
    {
        // position                     color                                   normal           uv
        {{-size,-size,-size}, constanMat.color, {0,0,0}, {0,0}},
        {{ size,-size,-size}, constanMat.color, {0,0,0}, {1,0}},
        {{ size, size,-size}, constanMat.color, {0,0,0}, {1,1}},
        {{-size, size,-size}, constanMat.color, {0,0,0}, {0,1}},
        {{-size,-size, size}, constanMat.color, {0,0,0}, {0,0}},
        {{ size,-size, size}, constanMat.color, {0,0,0}, {1,0}},
        {{ size, size, size}, constanMat.color, {0,0,0}, {1,1}},
        {{-size, size, size}, constanMat.color, {0,0,0}, {0,1}}
    };

    uint32_t indices[] =
    {
        0,1,2, 0,2,3,
        4,6,5, 4,7,6,
        4,5,1, 4,1,0,
        3,2,6, 3,6,7,
        1,5,6, 1,6,2,
        4,0,3, 4,3,7
    };

    geo->m_indexCount = 36;

    ComputeNormals(vertices, _countof(vertices), indices, _countof(indices));

    Bind(geo, vertices, _countof(vertices), indices, _countof(indices));

    // set local bounds (necessary pour que les box colliders puissent s'initialiser automatiquement)
    XMFLOAT3 localMin{ -size, -size, -size };
    XMFLOAT3 localMax{  size,  size,  size };
    geo->SetLocalBounds(localMin, localMax);

    // set vertices positions pour GetVerticesPos()
    std::vector<XMFLOAT3> vpos;
    vpos.reserve(_countof(vertices));
    for (size_t i = 0; i < _countof(vertices); ++i) vpos.push_back(vertices[i].position);
    geo->SetVerticesPos(vpos);

    m_geometries.emplace(m_name, geo);

    return geo;
}

Geometry* GeometryFactory::CreatePyramid(MaterialConstants constanMat)
{
    Geometry* geo = new Geometry();

    geo->SetName("Pyramid");

    float size = 1.0f;
    float height = 1.5f;

    Vertex vertices[] =
    {
        // Base
        {{-size, 0, -size}, constanMat.color, {0,0,0}, {0,0}},
        {{ size, 0, -size}, constanMat.color, {0,0,0}, {1,0}},
        {{ size, 0,  size}, constanMat.color, {0,0,0}, {1,1}},
        {{-size, 0,  size}, constanMat.color, {0,0,0}, {0,1}},

        // Top
        {{0, height, 0},    constanMat.color, {0,0,0}, {0.5f,0.5f}}
    };

    uint32_t indices[] =
    {
        // Base
        0,1,2,
        0,2,3,

        // Faces
        0,1,4,
        1,2,4,
        2,3,4,
        3,0,4
    };

    geo->m_indexCount = 18;

    ComputeNormals(vertices, _countof(vertices), indices, _countof(indices));

    Bind(geo, vertices, _countof(vertices), indices, _countof(indices));

    XMFLOAT3 localMin{ -size, 0.0f, -size };
    XMFLOAT3 localMax{  size, height,  size };
    geo->SetLocalBounds(localMin, localMax);

    std::vector<XMFLOAT3> vpos;
    vpos.reserve(_countof(vertices));
    for (size_t i = 0; i < _countof(vertices); ++i) vpos.push_back(vertices[i].position);
    geo->SetVerticesPos(vpos);

    m_geometries.emplace(m_name, geo);

    return geo;
}

Geometry* GeometryFactory::CreateSphere(MaterialConstants constantMat)
{
    Geometry* geo = new Geometry();

    geo->SetName("Sphere");

    const unsigned int latitudeSegments = 16;
    const unsigned int longitudeSegments = 32;
    const float radius = 0.5f;
    const float PI = 3.14159265358979323846f;

    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;

    vertices.reserve((latitudeSegments + 1) * (longitudeSegments + 1));
    indices.reserve(latitudeSegments * longitudeSegments * 6);

    for (unsigned int lat = 0; lat <= latitudeSegments; ++lat)
    {
        float v = static_cast<float>(lat) / static_cast<float>(latitudeSegments);
        float theta = v * PI;
        float sinTheta = sinf(theta);
        float cosTheta = cosf(theta);

        for (unsigned int lon = 0; lon <= longitudeSegments; ++lon)
        {
            float u = static_cast<float>(lon) / static_cast<float>(longitudeSegments);
            float phi = u * 2.0f * PI;
            float sinPhi = sinf(phi);
            float cosPhi = cosf(phi);

            float x = cosPhi * sinTheta * radius;
            float y = cosTheta * radius;
            float z = sinPhi * sinTheta * radius;

            vertices.push_back({ { x, y, z }, Color::NormalizeColor(constantMat.color), {0,0,0}, { u, 1.0f - v } });
        }
    }

    for (unsigned int lat = 0; lat < latitudeSegments; ++lat)
    {
        for (unsigned int lon = 0; lon < longitudeSegments; ++lon)
        {
            uint32_t first = lat * (longitudeSegments + 1) + lon;
            uint32_t second = first + (longitudeSegments + 1);

            indices.push_back(first);
            indices.push_back(second);
            indices.push_back(first + 1);

            indices.push_back(second);
            indices.push_back(second + 1);
            indices.push_back(first + 1);
        }
    }

    ComputeNormals(vertices.data(), vertices.size(), indices.data(), indices.size());

    Bind(geo, vertices.data(), vertices.size(), indices.data(), indices.size());

    // bounds pour sphere
    XMFLOAT3 localMin{ -radius, -radius, -radius };
    XMFLOAT3 localMax{  radius,  radius,  radius };
    geo->SetLocalBounds(localMin, localMax);

    // verts positions
    std::vector<XMFLOAT3> vpos;
    vpos.reserve(vertices.size());
    for (const auto& v : vertices) vpos.push_back(v.position);
    geo->SetVerticesPos(vpos);

    m_geometries.emplace(m_name, geo);

    return geo;
}

Geometry* GeometryFactory::CreatePlane(MaterialConstants constantMat)
{
    Geometry* geo = new Geometry();
    float size = 1.0f;
	float largerSize = .01f;

    geo->SetName("Plane");

    Vertex vertices[] =
    {
        {{-size,-largerSize,-size}, Color::NormalizeColor(constantMat.color), {0,0,0}, {0,0}},
        {{ size,-largerSize,-size}, Color::NormalizeColor(constantMat.color), {0,0,0}, {1,0}},
        {{ size,-largerSize, size}, Color::NormalizeColor(constantMat.color), {0,0,0}, {1,1}},
        {{-size,-largerSize, size}, Color::NormalizeColor(constantMat.color), {0,0,0}, {0,1}},
        {{-size,largerSize,-size}, Color::NormalizeColor(constantMat.color), {0,0,0}, {0,0} },
        {{ size,largerSize,-size}, Color::NormalizeColor(constantMat.color), {0,0,0}, {1,0}},
        {{ size,largerSize, size}, Color::NormalizeColor(constantMat.color), {0,0,0}, {1,1}},
        {{-size,largerSize, size}, Color::NormalizeColor(constantMat.color), {0,0,0}, {0,1}}
    };

    uint32_t indices[] =
    {
        0,2,1, 0,3,2,
        4,5,6, 4,6,7
    };

    geo->m_indexCount = 12;

    ComputeNormals(vertices, _countof(vertices), indices, _countof(indices));

    Bind(geo, vertices, _countof(vertices), indices, _countof(indices));

    XMFLOAT3 localMin{ -size, -largerSize, -size };
    XMFLOAT3 localMax{  size,  largerSize,  size };
    geo->SetLocalBounds(localMin, localMax);

    std::vector<XMFLOAT3> vpos;
    vpos.reserve(_countof(vertices));
    for (size_t i = 0; i < _countof(vertices); ++i) vpos.push_back(vertices[i].position);
    geo->SetVerticesPos(vpos);

    m_geometries.emplace(m_name, geo);

    return geo;
}

Geometry* GeometryFactory::CreateCylinder(MaterialConstants constanMat)
{
    Geometry* geo = new Geometry();
    
    geo->SetName("Cylinder");

    const unsigned int slices = 16;
    const float radius = 0.5f;
    const float height = 1.0f;
    const float halfH = height * 0.5f;
    const float PI = 3.14159265358979323846f;

    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;

    vertices.reserve(slices * 2 + 2);
    indices.reserve(slices * 12);

    for (unsigned int i = 0; i < slices; ++i)
    {
        float u = static_cast<float>(i) / static_cast<float>(slices);
        float theta = u * 2.0f * PI;
        float cx = cosf(theta) * radius;
        float cz = sinf(theta) * radius;

        vertices.push_back({ { cx,  halfH, cz }, constanMat.color, {0,0,0}, { u, 0.0f } }); // top
        vertices.push_back({ { cx, -halfH, cz }, constanMat.color, {0,0,0}, { u, 1.0f } }); // bottom
    }

    for (unsigned int i = 0; i < slices; ++i)
    {
        uint32_t top0 = i * 2;
        uint32_t bot0 = top0 + 1;
        uint32_t top1 = ((i + 1) % slices) * 2;
        uint32_t bot1 = top1 + 1;

        indices.push_back(top0);
        indices.push_back(bot0);
        indices.push_back(top1);

        indices.push_back(top1);
        indices.push_back(bot0);
        indices.push_back(bot1);
    }

    uint32_t topCenter = static_cast<uint32_t>(vertices.size());
    vertices.push_back({ { 0.0f, halfH, 0.0f }, constanMat.color, {0,0,0}, { 0.5f, 0.5f } });
    for (unsigned int i = 0; i < slices; ++i)
    {
        uint32_t a = topCenter;
        uint32_t b = ((i + 1) % slices) * 2;
        uint32_t c = i * 2;
        indices.push_back(a);
        indices.push_back(b);
        indices.push_back(c);
    }

    uint32_t botCenter = static_cast<uint32_t>(vertices.size());
    vertices.push_back({ { 0.0f, -halfH, 0.0f }, constanMat.color, {0,0,0}, { 0.5f, 0.5f } });
    for (unsigned int i = 0; i < slices; ++i)
    {
        uint32_t a = botCenter;
        uint32_t b = i * 2 + 1;
        uint32_t c = ((i + 1) % slices) * 2 + 1;
        indices.push_back(a);
        indices.push_back(b);
        indices.push_back(c);
    }

    ComputeNormals(vertices.data(), vertices.size(), indices.data(), indices.size());

    Bind(geo, vertices.data(), vertices.size(), indices.data(), indices.size());

    XMFLOAT3 localMin{ -radius, -halfH, -radius };
    XMFLOAT3 localMax{  radius,  halfH,  radius };
    geo->SetLocalBounds(localMin, localMax);

    std::vector<XMFLOAT3> vpos;
    vpos.reserve(vertices.size());
    for (const auto& v : vertices) vpos.push_back(v.position);
    geo->SetVerticesPos(vpos);

    m_geometries.emplace(m_name, geo);

    return geo;
}

Geometry* GeometryFactory::GetGeometry(PrimitiveType type, MaterialConstants constanMat)
{
    switch (type)
    {
    case PrimitiveType::Cube:
        if (m_geometries.find("Cube") != m_geometries.end())
            return m_geometries["Cube"];
        return CreateCube(constanMat);
    case PrimitiveType::Pyramid:
        if (m_geometries.find("Pyramid") != m_geometries.end())
            return m_geometries["Pyramid"];
        return CreatePyramid(constanMat);
    case PrimitiveType::Sphere:
        if (m_geometries.find("Sphere") != m_geometries.end())
            return m_geometries["Sphere"];
        return CreateSphere(constanMat);
    case PrimitiveType::Plane:
        if (m_geometries.find("Plane") != m_geometries.end())
            return m_geometries["Plane"];
        return CreatePlane(constanMat);
    case PrimitiveType::Cylinder:
        if (m_geometries.find("Cylinder") != m_geometries.end())
            return m_geometries["Cylinder"];
        return CreateCylinder(constanMat);
    default:
        OutputDebugStringA("GeometryFactory::GetGeometry: unknown primitive type\n");
        break;
    }

    return nullptr;
}

Geometry* GeometryFactory::Bind(Geometry* geo, Vertex* vertices, size_t vertexCount, uint32_t* indices, size_t indexCount)
{
    ID3D12Device* device = RenderSystem::Get().GetDevice();
    ID3D12CommandQueue* queue = RenderSystem::Get().GetCommandQueue();

    if (device == nullptr) {
        OutputDebugStringA("GeometryFactory::Bind failed: device is null\n");
        return nullptr;
    }
    if (queue == nullptr) {
        OutputDebugStringA("GeometryFactory::Bind failed: command queue is null\n");
        return nullptr;
    }

    // --- 1. Créer command allocator + command list temporaire ---
    ID3D12CommandAllocator* allocator = nullptr;
    ThrowIfFailed(device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&allocator)));

    ID3D12GraphicsCommandList* tempCmd = nullptr;
    ThrowIfFailed(device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, allocator, nullptr, IID_PPV_ARGS(&tempCmd)));

    // --- 2. Upload Vertex Buffer ---
    {
        const UINT vbSize = static_cast<UINT>(sizeof(Vertex) * vertexCount);
        CD3DX12_HEAP_PROPERTIES heapDefault(D3D12_HEAP_TYPE_DEFAULT);
        CD3DX12_RESOURCE_DESC resDesc = CD3DX12_RESOURCE_DESC::Buffer(vbSize);

        // Create default buffer in COMMON (avoid CreateCommittedResource initial state ignored warning)
        ThrowIfFailed(device->CreateCommittedResource(&heapDefault, D3D12_HEAP_FLAG_NONE, &resDesc,
            D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&geo->m_vertexBuffer)));

        // Transition COMMON -> COPY_DEST before copying
        {
            CD3DX12_RESOURCE_BARRIER barrierToCopy = CD3DX12_RESOURCE_BARRIER::Transition(
                geo->m_vertexBuffer,
                D3D12_RESOURCE_STATE_COMMON,
                D3D12_RESOURCE_STATE_COPY_DEST);
            tempCmd->ResourceBarrier(1, &barrierToCopy);
        }

        // Upload buffer kept in geo->m_vertexUploader
        ID3D12Resource* vbUpload;
        CD3DX12_HEAP_PROPERTIES heapUpload(D3D12_HEAP_TYPE_UPLOAD);
        ThrowIfFailed(device->CreateCommittedResource(&heapUpload, D3D12_HEAP_FLAG_NONE, &resDesc,
            D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&vbUpload)));

        void* data = nullptr;
        ThrowIfFailed(vbUpload->Map(0, nullptr, &data));
        memcpy(data, vertices, vbSize);
        vbUpload->Unmap(0, nullptr);

        tempCmd->CopyBufferRegion(geo->m_vertexBuffer, 0, vbUpload, 0, vbSize);

        // Transition COPY_DEST -> VERTEX_AND_CONSTANT_BUFFER
        CD3DX12_RESOURCE_BARRIER resBarrier = CD3DX12_RESOURCE_BARRIER::Transition(
            geo->m_vertexBuffer,
            D3D12_RESOURCE_STATE_COPY_DEST,
            D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

        tempCmd->ResourceBarrier(1, &resBarrier);

        geo->m_VBV.BufferLocation = geo->m_vertexBuffer->GetGPUVirtualAddress();
        geo->m_VBV.SizeInBytes = vbSize;
        geo->m_VBV.StrideInBytes = sizeof(Vertex);

        // keep upload buffer alive until GPU finished: store in geo
        geo->m_vertexUploader = vbUpload;
    }

    // --- 3. Upload Index Buffer ---
    {
        const UINT ibSize = static_cast<UINT>(sizeof(uint32_t) * indexCount);
        CD3DX12_HEAP_PROPERTIES heapDefault(D3D12_HEAP_TYPE_DEFAULT);
        CD3DX12_RESOURCE_DESC resDesc = CD3DX12_RESOURCE_DESC::Buffer(ibSize);

        // Create default index buffer in COMMON
        ThrowIfFailed(device->CreateCommittedResource(&heapDefault, D3D12_HEAP_FLAG_NONE, &resDesc,
            D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&geo->m_indexBuffer)));

        // Transition COMMON -> COPY_DEST before copying
        {
            CD3DX12_RESOURCE_BARRIER barrierToCopy = CD3DX12_RESOURCE_BARRIER::Transition(
                geo->m_indexBuffer,
                D3D12_RESOURCE_STATE_COMMON,
                D3D12_RESOURCE_STATE_COPY_DEST);
            tempCmd->ResourceBarrier(1, &barrierToCopy);
        }

        // Upload buffer kept in geo->m_indexUploader
        ID3D12Resource* ibUpload;
        CD3DX12_HEAP_PROPERTIES heapUpload(D3D12_HEAP_TYPE_UPLOAD);

        ThrowIfFailed(device->CreateCommittedResource(&heapUpload, D3D12_HEAP_FLAG_NONE, &resDesc,
            D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&ibUpload)));

        void* data = nullptr;
        ThrowIfFailed(ibUpload->Map(0, nullptr, &data));
        memcpy(data, indices, ibSize);
        ibUpload->Unmap(0, nullptr);

        tempCmd->CopyBufferRegion(geo->m_indexBuffer, 0, ibUpload, 0, ibSize);

        CD3DX12_RESOURCE_BARRIER resBarrier2 = CD3DX12_RESOURCE_BARRIER::Transition(
            geo->m_indexBuffer,
            D3D12_RESOURCE_STATE_COPY_DEST,
            D3D12_RESOURCE_STATE_INDEX_BUFFER);

        tempCmd->ResourceBarrier(1, &resBarrier2);

        geo->m_IBV.BufferLocation = geo->m_indexBuffer->GetGPUVirtualAddress();
        geo->m_IBV.Format = DXGI_FORMAT_R32_UINT;
        geo->m_IBV.SizeInBytes = ibSize;

        // keep upload buffer alive until GPU finished: store in geo
        geo->m_indexUploader = ibUpload;
    }

    // --- 4. Close + execute command list + wait fence ---
    ThrowIfFailed(tempCmd->Close());
    ID3D12CommandList* lists[] = { tempCmd };
    queue->ExecuteCommandLists(1, lists);

    // Fence
    ID3D12Fence* fence = nullptr;
    ThrowIfFailed(device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence)));

    UINT64 fenceValue = 1;
    HANDLE eventHandle = CreateEvent(nullptr, FALSE, FALSE, nullptr);

    ThrowIfFailed(queue->Signal(fence, fenceValue));

    if (fence->GetCompletedValue() < fenceValue)
    {
        ThrowIfFailed(fence->SetEventOnCompletion(fenceValue, eventHandle));
        if (eventHandle != 0)
            WaitForSingleObject(eventHandle, INFINITE);
    }
    if (eventHandle) CloseHandle(eventHandle);

    geo->DisposeUploaders();

    geo->m_indexCount = static_cast<uint32_t>(indexCount);

    // --- LIBÉRATION DES RESSOURCES LOCALES pour éviter fuites ---
    if (tempCmd) { tempCmd->Release(); tempCmd = nullptr; }
    if (allocator) { allocator->Release(); allocator = nullptr; }
    if (fence) { fence->Release(); fence = nullptr; }

    return geo;
}

Geometry* GeometryFactory::CreateCustom(Vertex* vertices, size_t vertexCount, uint32_t* indices, size_t indexCount, bool calculateNormals, bool dynamic)
{
    Geometry* geo = new Geometry();

    geo->SetName("Custom");

    if (calculateNormals)
        ComputeNormals(vertices, vertexCount, indices, indexCount);

    // compute local bounds from provided vertices
    XMFLOAT3 localMn{ std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity() };
    XMFLOAT3 localMx{ -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity() };
    if (vertexCount > 0 && vertices)
    {
        for (size_t i = 0; i < vertexCount; ++i)
        {
            const XMFLOAT3& p = vertices[i].position;
            localMn.x = XMMin(localMn.x, p.x); localMn.y = XMMin(localMn.y, p.y); localMn.z = XMMin(localMn.z, p.z);
            localMx.x = XMMax(localMx.x, p.x); localMx.y = XMMax(localMx.y, p.y); localMx.z = XMMax(localMx.z, p.z);
        }
    }
    else
    {
        localMn = XMFLOAT3{ -0.5f, -0.5f, -0.5f };
        localMx = XMFLOAT3{  0.5f,  0.5f,  0.5f };
    }

    // store vertices positions for later use
    {
        std::vector<XMFLOAT3> vpos;
        vpos.reserve(vertexCount);
        for (size_t i = 0; i < vertexCount; ++i) vpos.push_back(vertices[i].position);
        geo->SetVerticesPos(vpos);
    }

    if (dynamic)
    {
        ID3D12Device* device = RenderSystem::Get().GetDevice();
        if (!device) {
            OutputDebugStringA("GeometryFactory::CreateCustom dynamic: device is null\n");
            return nullptr;
        }

        const UINT vbSize = static_cast<UINT>(sizeof(Vertex) * vertexCount);
        CD3DX12_HEAP_PROPERTIES heapUpload(D3D12_HEAP_TYPE_UPLOAD);
        CD3DX12_RESOURCE_DESC vbDesc = CD3DX12_RESOURCE_DESC::Buffer(vbSize);

        // Vertex buffer in UPLOAD heap (mappable)
        ThrowIfFailed(device->CreateCommittedResource(
            &heapUpload,
            D3D12_HEAP_FLAG_NONE,
            &vbDesc,
            D3D12_RESOURCE_STATE_GENERIC_READ,
            nullptr,
            IID_PPV_ARGS(&geo->m_vertexBuffer)));

        // Map initial data
        UINT8* data = nullptr;
        CD3DX12_RANGE readRange(0, 0);
        ThrowIfFailed(geo->m_vertexBuffer->Map(0, &readRange, reinterpret_cast<void**>(&data)));
        memcpy(data, vertices, vbSize);
        geo->m_vertexBuffer->Unmap(0, nullptr);

        geo->m_VBV.BufferLocation = geo->m_vertexBuffer->GetGPUVirtualAddress();
        geo->m_VBV.SizeInBytes = vbSize;
        geo->m_VBV.StrideInBytes = static_cast<UINT>(sizeof(Vertex));

        // Index buffer remains created the same way (DEFAULT + uploader) as indices tend to be static
        {
            ID3D12Device* device = RenderSystem::Get().GetDevice();
            const UINT ibSize = static_cast<UINT>(sizeof(uint32_t) * indexCount);
            CD3DX12_HEAP_PROPERTIES heapDefault(D3D12_HEAP_TYPE_DEFAULT);
            CD3DX12_RESOURCE_DESC ibDesc = CD3DX12_RESOURCE_DESC::Buffer(ibSize);

            ThrowIfFailed(device->CreateCommittedResource(&heapDefault, D3D12_HEAP_FLAG_NONE, &ibDesc,
                D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&geo->m_indexBuffer)));

            // Create upload for index buffer
            ID3D12Resource* ibUpload = nullptr;
            CD3DX12_HEAP_PROPERTIES heapUpload2(D3D12_HEAP_TYPE_UPLOAD);
            ThrowIfFailed(device->CreateCommittedResource(&heapUpload2, D3D12_HEAP_FLAG_NONE, &ibDesc,
                D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&ibUpload)));

            void* idata = nullptr;
            ThrowIfFailed(ibUpload->Map(0, nullptr, &idata));
            memcpy(idata, indices, ibSize);
            ibUpload->Unmap(0, nullptr);

            // Use a temporary command list to copy index data like before
            ID3D12CommandAllocator* allocator = nullptr;
            ID3D12GraphicsCommandList* tempCmd = nullptr;
            ThrowIfFailed(device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&allocator)));
            ThrowIfFailed(device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, allocator, nullptr, IID_PPV_ARGS(&tempCmd)));

            // Transition COMMON -> COPY_DEST
            CD3DX12_RESOURCE_BARRIER barrierToCopy = CD3DX12_RESOURCE_BARRIER::Transition(
                geo->m_indexBuffer,
                D3D12_RESOURCE_STATE_COMMON,
                D3D12_RESOURCE_STATE_COPY_DEST);
            tempCmd->ResourceBarrier(1, &barrierToCopy);

            tempCmd->CopyBufferRegion(geo->m_indexBuffer, 0, ibUpload, 0, ibSize);

            CD3DX12_RESOURCE_BARRIER resBarrier2 = CD3DX12_RESOURCE_BARRIER::Transition(
                geo->m_indexBuffer,
                D3D12_RESOURCE_STATE_COPY_DEST,
                D3D12_RESOURCE_STATE_INDEX_BUFFER);
            tempCmd->ResourceBarrier(1, &resBarrier2);

            ThrowIfFailed(tempCmd->Close());
            ID3D12CommandList* lists[] = { tempCmd };
            RenderSystem::Get().GetCommandQueue()->ExecuteCommandLists(1, lists);

            // Wait for GPU
            ID3D12Fence* fence = nullptr;
            ThrowIfFailed(device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence)));
            UINT64 fenceValue = 1;
            HANDLE eventHandle = CreateEvent(nullptr, FALSE, FALSE, nullptr);
            ThrowIfFailed(RenderSystem::Get().GetCommandQueue()->Signal(fence, fenceValue));
            if (fence->GetCompletedValue() < fenceValue)
            {
                ThrowIfFailed(fence->SetEventOnCompletion(fenceValue, eventHandle));
                if (eventHandle) WaitForSingleObject(eventHandle, INFINITE);
            }
            if (eventHandle) CloseHandle(eventHandle);
            if (fence) { fence->Release(); fence = nullptr; }

            // Initialize index buffer view (was missing) so VBV/IBV are complete
            geo->m_IBV.BufferLocation = geo->m_indexBuffer->GetGPUVirtualAddress();
            geo->m_IBV.Format = DXGI_FORMAT_R32_UINT;
            geo->m_IBV.SizeInBytes = ibSize;

            geo->m_indexUploader = ibUpload;

            if (tempCmd) { tempCmd->Release(); tempCmd = nullptr; }
            if (allocator) { allocator->Release(); allocator = nullptr; }
        }

        geo->m_indexCount = static_cast<uint32_t>(indexCount);
    }
    else
    {
        Bind(geo, vertices, vertexCount, indices, indexCount);
    }

    // store computed bounds
    geo->SetLocalBounds(localMn, localMx);

    return geo;
}

void GeometryFactory::RegisterOBJ(const std::string& name, const std::string& path)
{
    std::ifstream file(path);
    ParentMultiPart parts;

    if (!file.is_open())
        return;

    std::vector<XMFLOAT3> positions;
    std::vector<XMFLOAT3> normals;
    std::vector<XMFLOAT2> uvs;

    std::vector<SubMesh> subs;
    subs.emplace_back();
    subs.back().name = "default";

    auto makeKey = [](int vi, int ti, int ni) -> uint64_t {
        uint64_t a = static_cast<uint64_t>(vi) & 0x1FFFFF;
        uint64_t b = (static_cast<uint64_t>(ti) & 0x1FFFFF) << 21;
        uint64_t c = (static_cast<uint64_t>(ni) & 0x1FFFFF) << 42;
        return a | b | c;
        };

    auto parseToken = [](const std::string& token, int& vi, int& ti, int& ni)
        {
            vi = ti = ni = 0;
            size_t p1 = token.find('/');
            if (p1 == std::string::npos)
            {
                if (!token.empty()) vi = std::stoi(token);
                return;
            }
            size_t p2 = token.find('/', p1 + 1);
            std::string sv = token.substr(0, p1);
            if (p2 == std::string::npos)
            {
                std::string st = token.substr(p1 + 1);
                if (!sv.empty()) vi = std::stoi(sv);
                if (!st.empty()) ti = std::stoi(st);
                return;
            }
            std::string st = token.substr(p1 + 1, p2 - p1 - 1);
            std::string sn = token.substr(p2 + 1);
            if (!sv.empty()) vi = std::stoi(sv);
            if (!st.empty()) ti = std::stoi(st);
            if (!sn.empty()) ni = std::stoi(sn);
        };

    auto fixIndex = [](int idx, size_t arrSize) -> int {
        if (idx == 0) return 0;
        if (idx < 0) return static_cast<int>(arrSize) + idx + 1;
        return idx;
        };

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string type;
        ss >> type;

        if (type == "o" || type == "g")
        {
            std::string name;
            ss >> std::ws;
            std::getline(ss, name);
            if (name.empty()) name = (type == "o") ? "object" : "group";
            subs.emplace_back();
            subs.back().name = name;
            continue;
        }

        if (type == "v")
        {
            XMFLOAT3 p; ss >> p.x >> p.y >> p.z;
            positions.push_back(p);
        }
        else if (type == "vt")
        {
            XMFLOAT2 uv; ss >> uv.x >> uv.y;
            uv.y = 1.f - uv.y;
            uvs.push_back(uv);
        }
        else if (type == "vn")
        {
            XMFLOAT3 n; ss >> n.x >> n.y >> n.z;
            normals.push_back(n);
        }
        else if (type == "f")
        {
            std::vector<std::string> faceTokens;
            std::string tok;
            while (ss >> tok) faceTokens.push_back(tok);
            if (faceTokens.size() < 3) continue;

            SubMesh& cur = subs.back();

            auto getIndexForToken = [&](const std::string& tkn) -> uint32_t {
                int vi = 0, ti = 0, ni = 0;
                parseToken(tkn, vi, ti, ni);
                vi = fixIndex(vi, positions.size());
                ti = fixIndex(ti, uvs.size());
                ni = fixIndex(ni, normals.size());

                uint64_t key = makeKey(vi, ti, ni);
                auto it = cur.cache.find(key);
                if (it != cur.cache.end()) return it->second;

                Vertex v{};
                if (vi > 0 && static_cast<size_t>(vi) <= positions.size()) v.position = positions[vi - 1];
                else v.position = { 0.f, 0.f, 0.f };

                if (ti > 0 && static_cast<size_t>(ti) <= uvs.size()) v.uv = uvs[ti - 1];
                else v.uv = { 0.f, 0.f };

                if (ni > 0 && static_cast<size_t>(ni) <= normals.size()) v.Normal = normals[ni - 1];
                else v.Normal = { 0.f, 1.f, 0.f };

                v.color = { 1.f, 1.f, 1.f, 1.f };

                uint32_t newIndex = static_cast<uint32_t>(cur.vertices.size());
                cur.vertices.push_back(v);
                cur.cache.emplace(key, newIndex);
                return newIndex;
                };


            for (size_t i = 1; i + 1 < faceTokens.size(); ++i)
            {
                cur.indices.push_back(getIndexForToken(faceTokens[0]));
                cur.indices.push_back(getIndexForToken(faceTokens[i]));
                cur.indices.push_back(getIndexForToken(faceTokens[i + 1]));
            }
        }
    }

    file.close();

    XMFLOAT3 modelMn{ std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity() };
    XMFLOAT3 modelMx{ -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity() };

    for (const auto& sub : subs)
    {
        if (sub.vertices.empty()) continue;
        for (const auto& v : sub.vertices)
        {
            modelMn.x = XMMin(modelMn.x, v.position.x);
            modelMn.y = XMMin(modelMn.y, v.position.y);
            modelMn.z = XMMin(modelMn.z, v.position.z);
            modelMx.x = XMMax(modelMx.x, v.position.x);
            modelMx.y = XMMax(modelMx.y, v.position.y);
            modelMx.z = XMMax(modelMx.z, v.position.z);
        }
    }

    XMFLOAT3 modelCenter = XMFLOAT3{ (modelMn.x + modelMx.x) * 0.5f, (modelMn.y + modelMx.y) * 0.5f, (modelMn.z + modelMx.z) * 0.5f };

    // create parts
    std::vector<MultiPart> localParts;

    for (auto& sub : subs)
    {
        if (sub.vertices.empty() || sub.indices.empty()) continue;

        XMFLOAT3 mn = sub.vertices[0].position;
        XMFLOAT3 mx = sub.vertices[0].position;
        for (const auto& v : sub.vertices)
        {
            mn.x = XMMin(mn.x, v.position.x); mn.y = XMMin(mn.y, v.position.y); mn.z = XMMin(mn.z, v.position.z);
            mx.x = XMMax(mx.x, v.position.x); mx.y = XMMax(mx.y, v.position.y); mx.z = XMMax(mx.z, v.position.z);
        }
        XMFLOAT3 centerWorld{ (mn.x + mx.x) * 0.5f, (mn.y + mx.y) * 0.5f, (mn.z + mx.z) * 0.5f };

        std::vector<Vertex> localVerts = sub.vertices;
        for (auto& v : localVerts)
        {
            v.position.x -= centerWorld.x;
            v.position.y -= centerWorld.y;
            v.position.z -= centerWorld.z;
        }

        std::vector<uint32_t> indicesCopy = sub.indices;
        Geometry* geo = GeometryFactory::CreateCustom(localVerts.data(), localVerts.size(), indicesCopy.data(), indicesCopy.size(), false, false);
        if (!geo) continue;

        std::vector<XMFLOAT3> vpos;
        vpos.reserve(localVerts.size());
        for (const auto& lv : localVerts) vpos.push_back(lv.position);
        geo->SetVerticesPos(vpos);
        geo->SetName(sub.name);

        XMFLOAT3 localMn{ mn.x - centerWorld.x, mn.y - centerWorld.y, mn.z - centerWorld.z };
        XMFLOAT3 localMx{ mx.x - centerWorld.x, mx.y - centerWorld.y, mx.z - centerWorld.z };
        geo->SetLocalBounds(localMn, localMx);
        XMFLOAT3 halfLocal{ (localMx.x - localMn.x) * 0.5f, (localMx.y - localMn.y) * 0.5f, (localMx.z - localMn.z) * 0.5f };

        MultiPart mp;
        mp.geom = geo;
        mp.localOffset = centerWorld;
        mp.halfExtents = halfLocal;
        mp.worldPosition = centerWorld;

        localParts.push_back(std::move(mp));
    }

    if (!localParts.empty())
    {
        std::lock_guard<std::mutex> lock(s_multiPartsMutex);
        auto &vec = s_multiParts[name];
        vec.reserve(vec.size() + localParts.size());
        vec.insert(vec.end(),
                   std::make_move_iterator(localParts.begin()),
                   std::make_move_iterator(localParts.end()));
    }
}

std::vector<MultiPart> GeometryFactory::GetOBJ(const std::string& name)
{
	std::lock_guard<std::mutex> lock(s_multiPartsMutex);
    auto it = s_multiParts.find(name);
    if (it != s_multiParts.end()) return it->second;
    return {};
}

bool GeometryFactory::HasOBJ(const std::string& name)
{
    std::lock_guard<std::mutex> lock(s_multiPartsMutex);
    return s_multiParts.find(name) != s_multiParts.end();
}

