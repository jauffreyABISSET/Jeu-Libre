#include "pch.h"
#include "RenderSystem.h"
#include <algorithm>
#include <wincodec.h>
#include "LightManager.h"
#include <dxgidebug.h>
#include "Render/ParticleManager.h"
#include "GeometryFactory.h"
#include <unordered_set>
#include "Engine/Scene.h"

constexpr UINT kMaxObjects = 4096;

RenderSystem& RenderSystem::Get()
{
    static RenderSystem instance;
    return instance;
}

RenderSystem::RenderSystem(ID3D12Device* device,
    ID3D12CommandQueue* queue,
    UINT descriptorCount)
    : m_Device(device)
    , m_Queue(queue)
    , m_Heap()
    , m4xMsaaState(false)
{
    std::fill(std::begin(mFenceValues),
        std::end(mFenceValues),
        0);

    m_Heap.Create(m_Device, descriptorCount);

    // ======================
    // ROOT SIGNATURE
    // ======================
    //
    // Root 0 -> ObjectCB (b0)
    // Root 1 -> Texture table (t0..t15)
    // Root 2 -> MaterialCB (b1)
    // Root 3 -> LightCB (b2)
    // Root 4 -> Particle SRV table (t16)
    //

    CD3DX12_DESCRIPTOR_RANGE texTable;

    texTable.Init(
        D3D12_DESCRIPTOR_RANGE_TYPE_SRV,
        16,
        0);

    // descriptor range for particle SRV (single SRV at t16)
    CD3DX12_DESCRIPTOR_RANGE particleRange;
    particleRange.Init(
        D3D12_DESCRIPTOR_RANGE_TYPE_SRV,
        1,
        16);

    // now 5 root parameters
    CD3DX12_ROOT_PARAMETER rootParams[5];

    rootParams[0].InitAsConstantBufferView(0);

    rootParams[1].InitAsDescriptorTable(
        1,
        &texTable,
        D3D12_SHADER_VISIBILITY_PIXEL);

    rootParams[2].InitAsConstantBufferView(1);

    rootParams[3].InitAsConstantBufferView(2);

    rootParams[4].InitAsDescriptorTable(
        1,
        &particleRange,
        D3D12_SHADER_VISIBILITY_ALL);

    // ======================
    // SAMPLER
    // ======================

    CD3DX12_STATIC_SAMPLER_DESC sampler(
        0,
        D3D12_FILTER_MIN_MAG_MIP_LINEAR,
        D3D12_TEXTURE_ADDRESS_MODE_WRAP,
        D3D12_TEXTURE_ADDRESS_MODE_WRAP,
        D3D12_TEXTURE_ADDRESS_MODE_WRAP
    );

    // ======================
    // ROOT DESC
    // ======================

    CD3DX12_ROOT_SIGNATURE_DESC rootSigDesc;

    rootSigDesc.Init(
        _countof(rootParams),
        rootParams,
        1,
        &sampler,
        D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT
    );

    ID3DBlob* serializedRootSig = nullptr;
    ID3DBlob* errorBlob = nullptr;

    ThrowIfFailed(
        D3D12SerializeRootSignature(
            &rootSigDesc,
            D3D_ROOT_SIGNATURE_VERSION_1,
            &serializedRootSig,
            &errorBlob));

    if (errorBlob) {
#if defined(_DEBUG) || defined(DEBUG)
        OutputDebugStringA(
            (char*)errorBlob->GetBufferPointer());
#endif
    }

    ThrowIfFailed(
        device->CreateRootSignature(
            0,
            serializedRootSig->GetBufferPointer(),
            serializedRootSig->GetBufferSize(),
            IID_PPV_ARGS(&m_globalRootSignature)));

    CreateConstantBuffer();
}

bool RenderSystem::Get4xMsaaState()const
{
    return m4xMsaaState;
}

void RenderSystem::Set4xMsaaState(bool value)
{
    if (m4xMsaaState != value)
    {
        m4xMsaaState = value;

        CreateSwapChain();

        if (auto engineApp = &GameManager::GetInstance()->GetAppManager())
        {
            engineApp->OnResize();
        }
    }
}

ID3D12Device* RenderSystem::GetDevice()
{
    return m_Device;
}

void RenderSystem::SetDevice(ID3D12Device* device)
{
    m_Device = device;
}

ID3D12Device* RenderSystem::GetD3DDevice() const
{
    return md3dDevice;
}

void RenderSystem::SetD3DDevice(ID3D12Device* device)
{
    md3dDevice = device;
}

ID3D12CommandQueue* RenderSystem::GetQueue()
{
    return m_Queue;
}

ID3D12CommandQueue* RenderSystem::GetCommandQueue() const
{
    return mCommandQueue;
}

ID3D12CommandAllocator* RenderSystem::GetCommandAllocator() const
{
    return mDirectCmdListAlloc;
}

ID3D12GraphicsCommandList* RenderSystem::GetCommandList() const
{
    return mCommandList;
}
DescriptorHeap* RenderSystem::GetHeap()
{
    return &m_Heap;
}

ID3D12RootSignature* RenderSystem::GetRootSignature()
{
    return m_globalRootSignature;
}

IDXGISwapChain* RenderSystem::GetSwapChain() const
{
    return mSwapChain;
}

void RenderSystem::SetSwapChain(IDXGISwapChain* swapChain)
{
    mSwapChain = swapChain;
}

void RenderSystem::CreateRtvAndDsvDescriptorHeaps()
{
    D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc;
    rtvHeapDesc.NumDescriptors = SwapChainBufferCount;
    rtvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
    rtvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
    rtvHeapDesc.NodeMask = 0;
    ThrowIfFailed(md3dDevice->CreateDescriptorHeap(
        &rtvHeapDesc, IID_PPV_ARGS(&mRtvHeap)));


    D3D12_DESCRIPTOR_HEAP_DESC dsvHeapDesc;
    dsvHeapDesc.NumDescriptors = 1;
    dsvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
    dsvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
    dsvHeapDesc.NodeMask = 0;
    ThrowIfFailed(md3dDevice->CreateDescriptorHeap(
        &dsvHeapDesc, IID_PPV_ARGS(&mDsvHeap)));

    mRtvDescriptorSize = md3dDevice->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    mDsvDescriptorSize = md3dDevice->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_DSV);
    mCbvSrvUavDescriptorSize = md3dDevice->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
}

void RenderSystem::CreateCommandObjects()
{
    D3D12_COMMAND_QUEUE_DESC queueDesc = {};
    queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
    ThrowIfFailed(GetD3DDevice()->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&mCommandQueue)));

    ThrowIfFailed(GetD3DDevice()->CreateCommandAllocator(
        D3D12_COMMAND_LIST_TYPE_DIRECT,
        IID_PPV_ARGS(&mDirectCmdListAlloc)));

    ThrowIfFailed(GetD3DDevice()->CreateCommandList(
        0,
        D3D12_COMMAND_LIST_TYPE_DIRECT,
        mDirectCmdListAlloc,
        nullptr,
        IID_PPV_ARGS(&mCommandList)));
    mCommandList->Close();

    ThrowIfFailed(GetD3DDevice()->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&mFence)));
    mCurrentFence = 0;

    for (int i = 0; i < SwapChainBufferCount; ++i)
        mFenceValues[i] = mCurrentFence;

#if defined(_DEBUG) || defined(DEBUG)
    OutputDebugStringA("RenderSystem::CreateCommandObjects() - fence created\n");
#endif
}

void RenderSystem::CreateSwapChain()
{
    if (mSwapChain) {
        mSwapChain->SetFullscreenState(false, nullptr);
    }

    if (mdxgiFactory == nullptr) {
#if defined(_DEBUG) || defined(DEBUG)
        OutputDebugStringA("RenderSystem::CreateSwapChain failed: mdxgiFactory is null\n");
#endif
        return;
    }
    if (mCommandQueue == nullptr) {
#if defined(_DEBUG) || defined(DEBUG)
        OutputDebugStringA("RenderSystem::CreateSwapChain failed: mCommandQueue is null\n");
#endif
        return;
    }

    DXGI_SWAP_CHAIN_DESC sd;

    auto* window = GameManager::GetInstance()->GetWindow();
    HWND hwnd = window->GetHandle();
    if (hwnd == nullptr) {
#if defined(_DEBUG) || defined(DEBUG)
        OutputDebugStringA("RenderSystem::CreateSwapChain failed: window handle is null\n");
#endif
        return;
    }

    sd.BufferDesc.Width = window->GetClientWidth();
    sd.BufferDesc.Height = window->GetClientHeight();
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.BufferDesc.Format = mBackBufferFormat;
    sd.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
    sd.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
    sd.SampleDesc.Count = m4xMsaaState ? 2 : 1;
    sd.SampleDesc.Quality = m4xMsaaState ? (m4xMsaaQuality - 1) : 0;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = SwapChainBufferCount;
    sd.OutputWindow = hwnd;
    sd.Windowed = true;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

    ThrowIfFailed(mdxgiFactory->CreateSwapChain(
        mCommandQueue,
        &sd,
        &mSwapChain));
}

// -----------------------------------------------------------------------------
// New helpers: bounding + frustum helpers
// -----------------------------------------------------------------------------
void RenderSystem::ComputeGeometryBoundingData(Geometry* geo,
    const XMMATRIX& world,
    XMFLOAT3& outWorldCenter,
    float& outApproxRadius,
    XMVECTOR& outAxisX,
    XMVECTOR& outAxisY,
    XMVECTOR& outAxisZ,
    XMFLOAT3& outHalfExtents) const
{
    // Local bounds
    XMFLOAT3 localMin = geo->GetLocalMin();
    XMFLOAT3 localMax = geo->GetLocalMax();

    XMFLOAT3 localCenter{
        (localMin.x + localMax.x) * 0.5f,
        (localMin.y + localMax.y) * 0.5f,
        (localMin.z + localMax.z) * 0.5f
    };

    outHalfExtents = XMFLOAT3(
        (localMax.x - localMin.x) * 0.5f,
        (localMax.y - localMin.y) * 0.5f,
        (localMax.z - localMin.z) * 0.5f
    );

    // approx radius (length of half extents)
    XMVECTOR he = XMLoadFloat3(&outHalfExtents);
    outApproxRadius = XMVectorGetX(XMVector3Length(he));

    // world center position
    XMVECTOR localCenterV = XMLoadFloat3(&localCenter);
    XMVECTOR worldCenterV = XMVector3Transform(localCenterV, world);

    XMStoreFloat3(&outWorldCenter, worldCenterV);

    // world axes (transform normals)
    outAxisX = XMVector3TransformNormal(XMVectorSet(1.f, 0.f, 0.f, 0.f), world);
    outAxisY = XMVector3TransformNormal(XMVectorSet(0.f, 1.f, 0.f, 0.f), world);
    outAxisZ = XMVector3TransformNormal(XMVectorSet(0.f, 0.f, 1.f, 0.f), world);
}


bool RenderSystem::IsEntityVisible(Entity* e, Geometry* geo, const XMMATRIX& world, const XMFLOAT4 planes[6]) const
{
    if (!e || !geo) return false;

    XMFLOAT3 worldMin, worldMax;
    bool haveAABB = false;

    if (auto boxComp = e->GetComponent<ComponentBoxCollider>())
    {
        auto aabb = boxComp->ComputeWorldAABB();
        worldMin = aabb.first;
        worldMax = aabb.second;
        haveAABB = true;
    }
    else if (auto sphereComp = e->GetComponent<ComponentSphereCollider>())
    {
        auto pr = sphereComp->ComputeWorldSphere();
        XMFLOAT3 centre = pr.first;
        float radius = pr.second;

        worldMin = XMFLOAT3{ centre.x - radius, centre.y - radius, centre.z - radius };
        worldMax = XMFLOAT3{ centre.x + radius, centre.y + radius, centre.z + radius };
        haveAABB = true;
    }
    else
    {
        XMFLOAT3 localMin = geo->GetLocalMin();
        XMFLOAT3 localMax = geo->GetLocalMax();
        ComputeWorldAABBFromLocal(localMin, localMax, world, worldMin, worldMax);
        haveAABB = true;
    }

    if (!haveAABB)
        return false;

    // Test AABB vs frustum (conservative)
    return AABBIntersectsFrustum(worldMin, worldMax, planes);
}

bool RenderSystem::IsVisibleHybrid(Geometry* geo, const XMMATRIX& world, const XMFLOAT4 planes[6]) const
{
    if (!geo)
        return false;

    XMFLOAT3 localMin = geo->GetLocalMin();
    XMFLOAT3 localMax = geo->GetLocalMax();
    XMFLOAT3 localCenter{
        (localMin.x + localMax.x) * 0.5f,
        (localMin.y + localMax.y) * 0.5f,
        (localMin.z + localMax.z) * 0.5f
    };
    XMFLOAT3 halfExtents{
        (localMax.x - localMin.x) * 0.5f,
        (localMax.y - localMin.y) * 0.5f,
        (localMax.z - localMin.z) * 0.5f
    };

    // approximate bounding sphere radius
    XMVECTOR he = XMLoadFloat3(&halfExtents);
    float approxRadius = XMVectorGetX(XMVector3Length(he));

    // world center of geometry
    XMVECTOR localCenterV = XMLoadFloat3(&localCenter);
    XMVECTOR worldCenterV = XMVector3Transform(localCenterV, world);
    XMFLOAT3 worldCenter; XMStoreFloat3(&worldCenter, worldCenterV);

    // quick sphere reject against frustum planes
    for (int p = 0; p < 6; ++p) {
        const XMFLOAT4& pl = planes[p];
        float dist = pl.x * worldCenter.x + pl.y * worldCenter.y + pl.z * worldCenter.z + pl.w;
        if (dist < -approxRadius)
            return false;
    }

    // compute world axes to estimate OBB extents projection
    XMVECTOR axisX = XMVector3TransformNormal(XMVectorSet(1.f, 0.f, 0.f, 0.f), world);
    XMVECTOR axisY = XMVector3TransformNormal(XMVectorSet(0.f, 1.f, 0.f, 0.f), world);
    XMVECTOR axisZ = XMVector3TransformNormal(XMVectorSet(0.f, 0.f, 1.f, 0.f), world);

    float ex = halfExtents.x;
    float ey = halfExtents.y;
    float ez = halfExtents.z;

    for (int p = 0; p < 6; ++p) {
        const XMFLOAT4& pl = planes[p];
        XMVECTOR n = XMVectorSet(pl.x, pl.y, pl.z, 0.0f);

        XMVECTOR cDot = XMVector3Dot(n, worldCenterV);
        float centerDist = XMVectorGetX(cDot) + pl.w;

        float r =
            fabsf(ex * XMVectorGetX(XMVector3Dot(n, axisX))) +
            fabsf(ey * XMVectorGetX(XMVector3Dot(n, axisY))) +
            fabsf(ez * XMVectorGetX(XMVector3Dot(n, axisZ)));

        if (centerDist + r < 0.0f)
            return false;
    }

    return true;
}

bool RenderSystem::ComputeFrustumSphere(const XMFLOAT4 planes[6], const XMFLOAT3& center, float radius) const
{
    for (int i = 0; i < 6; ++i) {
        const XMFLOAT4& p = planes[i];
        float dist = p.x * center.x + p.y * center.y + p.z * center.z + p.w;
        if (dist < -radius)
            return false;
    }
    return true;
}

void RenderSystem::Render(ID3D12GraphicsCommandList* cmd, Camera* cam)
{
    GameManager* gm = GameManager::GetInstance();

    std::vector<Entity*> entities;
    if (!m_renderSceneFilter.empty()) {
        // Collect entities from all scenes in the filter, avoiding duplicates
        std::unordered_set<Entity*> seen;
        entities.reserve(256);
        for (Scene* s : m_renderSceneFilter) {
            if (!s) continue;
            auto sceneEntities = s->GetEntitiesOfThisScene();
            for (Entity* e : sceneEntities) {
                if (!e) continue;
                if (seen.insert(e).second)
                    entities.push_back(e);
            }
        }
    }
    else {
        entities = gm->GetEntityManager().GetEntities();
    }

    ID3D12DescriptorHeap* heapsArr[2] = { m_Heap.GetHeap(), nullptr };
    int heapCount = 1;
    ID3D12DescriptorHeap* particleHeap = ParticleManager::GetPM()->GetDescriptorHeap();
    if (particleHeap)
    {
        heapsArr[1] = particleHeap;
        heapCount = 2;
    }

    cmd->SetDescriptorHeaps(heapCount, heapsArr);
    cmd->SetGraphicsRootSignature(m_globalRootSignature);

    // cb contient 3 matrices
    UINT cbSize = sizeof(DirectX::XMFLOAT4X4) * 3;
    UINT alignedSize = (cbSize + 255) & ~255u;

    XMMATRIX view = cam->GetView();
    XMMATRIX proj = cam->GetProj();
    XMMATRIX viewProj = XMMatrixMultiply(view, proj);

	XMFLOAT3 boxMin, boxMax;
    ComputeWorldAABBFromLocal(
        XMFLOAT3(-1.f, -1.f, -1.f),
        XMFLOAT3(1.f, 1.f, 1.f),
        XMMatrixIdentity(),
        boxMin,
		boxMax);

    std::vector<Entity*> nonUIEntities;
    std::vector<Entity*> uiEntities;
    nonUIEntities.reserve(entities.size());
    uiEntities.reserve(entities.size());

    for (Entity* e : entities)
    {
        if (!e || !e->IsActive())
            continue;

        auto mr = e->GetComponent<ComponentMeshRenderer>();
        if (!mr)
            continue;

        Material* mat = mr->GetMaterial();
        if (!mat)
            continue;

        if (mat->IsUI())
            uiEntities.push_back(e);
        else
            nonUIEntities.push_back(e);
    }


    {
        D3D12_GPU_DESCRIPTOR_HANDLE particleSrv = ParticleManager::GetPM()->GetSRVGpuHandle();
        if (particleSrv.ptr != 0)
        {
            cmd->SetGraphicsRootDescriptorTable(4, particleSrv);
        }
    }

    size_t idx = 0;
    auto processList = [&](const std::vector<Entity*>& list, bool treatAsUI)
    {
        for (Entity* e : list)
        {
            if (!e || !e->IsActive())
                continue;

            auto meshComp = e->GetComponent<ComponentMeshRenderer>();
            if (meshComp == nullptr) continue; 
            if (!meshComp->IsVisible()) continue;

            if (idx >= kMaxObjects) {
#if defined(_DEBUG) || defined(DEBUG)
                OutputDebugStringA("RenderSystem::Render: reached kMaxObjects limit\n");
#endif
                break;
            }

            auto tr = &e->m_transform;
            auto mr = e->GetComponent<ComponentMeshRenderer>();

            if (!tr || !mr) {
#if defined(_DEBUG) || defined(DEBUG)
                OutputDebugStringA("DEBUG:   skip - no transform or no mesh renderer\n");
#endif
                continue;
            }

            Material* mat = mr->GetMaterial();
            Geometry* geo = mr->GetGeometry();

            if (!mat) {
#if defined(_DEBUG) || defined(DEBUG)
                OutputDebugStringA("RenderSystem::Render: skip - material is null\n");
#endif
                continue;
            }

            if (!mat->IsInitialized()) {
                mat->Initialize();
                if (!mat->IsInitialized()) {
#if defined(_DEBUG) || defined(DEBUG)
                    OutputDebugStringA("RenderSystem::Render: skip - material failed to initialize\n");
#endif
                    continue;
                }
            }

            if (!mat->GetPSO()) {
#if defined(_DEBUG) || defined(DEBUG)
                OutputDebugStringA("RenderSystem::Render: skip - material PSO is null\n");
#endif
                continue;
            }

            // Assurer que la table SRV est liée (attendue par les materials/shaders)
            CD3DX12_GPU_DESCRIPTOR_HANDLE gpuHandleTest{};
            ID3D12DescriptorHeap* srvHeap = m_Heap.GetHeap();
            if (srvHeap)
            {
                gpuHandleTest = CD3DX12_GPU_DESCRIPTOR_HANDLE(srvHeap->GetGPUDescriptorHandleForHeapStart());
            }
            else
            {
                OutputDebugStringA("DBG: srvHeap is null when creating gpuHandleTest\n");
            }
            cmd->SetGraphicsRootDescriptorTable(1, gpuHandleTest);

            // Bind material & geometry
            mat->Bind(cmd);

            if (!geo) {
#if defined(_DEBUG) || defined(DEBUG)
                OutputDebugStringA("RenderSystem::Render: skip - geometry is null\n");
#endif
                continue;
            }
            geo->Bind(cmd);

            XMMATRIX world = tr->GetWorldMatrix();

            bool isUI = treatAsUI || mat->IsUI();

            #if defined(_DEBUG) || defined(DEBUG)
            // debug: vérifier que geo et transform sont valides avant cull
            {
                XMFLOAT3 chkMin, chkMax;
                ComputeWorldAABBFromLocal(
                    geo->GetLocalMin(),
                    geo->GetLocalMax(),
                    world,
                    chkMin, chkMax);
            }
            #endif

            XMMATRIX viewLoc;
            XMMATRIX projLoc;
            if (isUI)
            {
                viewLoc = XMMatrixIdentity();
                float w = static_cast<float>(GameManager::GetInstance()->GetWindow()->GetClientWidth());
                float h = static_cast<float>(GameManager::GetInstance()->GetWindow()->GetClientHeight());

                projLoc = XMMatrixOrthographicOffCenterLH(0.0f, w, h, 0.0f, -100.0f, 100.0f);
            }
            else
            {
                viewLoc = cam->GetView();
                projLoc = cam->GetProj();
            }

            XMMATRIX wvp = world * viewLoc * projLoc;

            XMMATRIX worldInvTranspose = XMMatrixInverse(nullptr, world);
            worldInvTranspose = XMMatrixTranspose(worldInvTranspose);

            XMMATRIX wvpT = XMMatrixTranspose(wvp);
            XMMATRIX worldT = XMMatrixTranspose(world);

            DirectX::XMFLOAT4X4 wvpF;
            DirectX::XMFLOAT4X4 worldF;
            DirectX::XMFLOAT4X4 worldInvF;
            XMStoreFloat4x4(&wvpF, wvpT);
            XMStoreFloat4x4(&worldF, worldT);
            XMStoreFloat4x4(&worldInvF, worldInvTranspose);

            UINT64 offset = static_cast<UINT64>(idx) * alignedSize;
            uint8_t* dest = reinterpret_cast<uint8_t*>(m_ObjectCBMappedData) + offset;

            size_t ofs0 = 0;
            size_t ofs1 = ofs0 + sizeof(wvpF);
            size_t ofs2 = ofs1 + sizeof(worldF);
            size_t ofs3 = ofs2 + sizeof(worldInvF);

            memcpy(dest + ofs0, &wvpF, sizeof(wvpF));
            memcpy(dest + ofs1, &worldF, sizeof(worldF));
            memcpy(dest + ofs2, &worldInvF, sizeof(worldInvF));

            D3D12_GPU_VIRTUAL_ADDRESS cbAddress = m_ObjectConstantBuffer->GetGPUVirtualAddress() + offset;
            cmd->SetGraphicsRootConstantBufferView(0, cbAddress);
            cmd->SetGraphicsRootConstantBufferView(
                3,
                gm->GetLightManager().GetLightCB()->GetGPUVirtualAddress()
            );

            cmd->DrawIndexedInstanced(geo->GetIndexCount(), 1, 0, 0, 0);

            ++idx;
        }
    };

    // Première passe : géométrie (non-UI)
    processList(nonUIEntities, false);

    if (m_ParticleDrawCB && m_ParticleDrawCBMappedData)
    {
        XMMATRIX view = cam->GetView();
        XMMATRIX proj = cam->GetProj();
        XMMATRIX viewProj = XMMatrixMultiply(view, proj);
        XMMATRIX viewProjT = XMMatrixTranspose(viewProj);

        DirectX::XMFLOAT4X4 vpF;
        XMStoreFloat4x4(&vpF, viewProjT);

        memcpy(m_ParticleDrawCBMappedData, &vpF, sizeof(vpF));

        float screen[2] = {
            static_cast<float>(GameManager::GetInstance()->GetWindow()->GetClientWidth()),
            static_cast<float>(GameManager::GetInstance()->GetWindow()->GetClientHeight())
        };
        memcpy(reinterpret_cast<uint8_t*>(m_ParticleDrawCBMappedData) + sizeof(vpF), screen, sizeof(screen));

        cmd->SetGraphicsRootConstantBufferView(0, m_ParticleDrawCB->GetGPUVirtualAddress());
    }

    {
        D3D12_GPU_DESCRIPTOR_HANDLE particleSrv = ParticleManager::GetPM()->GetSRVGpuHandle();
        if (particleSrv.ptr != 0)
        {
            cmd->SetGraphicsRootDescriptorTable(4, particleSrv);
        }
    }

    ID3D12PipelineState* particlePso = ParticleManager::GetPM()->GetGraphicsPSO();
    if (particlePso)
    {
        cmd->SetPipelineState(particlePso);
        cmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_POINTLIST);

        if (auto pm = ParticleManager::GetPM())
        {
            pm->Draw(mCommandList); 
        }
    }

    processList(uiEntities, true);

    if (heapsArr[0]) {
        D3D12_GPU_DESCRIPTOR_HANDLE gpuStart = heapsArr[0]->GetGPUDescriptorHandleForHeapStart();
        D3D12_CPU_DESCRIPTOR_HANDLE cpuStart = heapsArr[0]->GetCPUDescriptorHandleForHeapStart();
    }
    else {
#if defined(_DEBUG) || defined(DEBUG)
        OutputDebugStringA("DEBUG: RenderSystem::Render - descriptor heap is null\n");
#endif
    }
}

void RenderSystem::CreateConstantBuffer()
{
    ID3D12Device* device = GetDevice();

    UINT cbSize = sizeof(XMFLOAT4X4) * 3 + sizeof(XMFLOAT4);
    UINT alignedSize = (cbSize + 255) & ~255u;
    UINT64 totalSize = static_cast<UINT64>(alignedSize) * kMaxObjects;

    CD3DX12_HEAP_PROPERTIES heapProps(D3D12_HEAP_TYPE_UPLOAD);
    CD3DX12_RESOURCE_DESC resDesc = CD3DX12_RESOURCE_DESC::Buffer(totalSize);

    ThrowIfFailed(device->CreateCommittedResource(
        &heapProps,
        D3D12_HEAP_FLAG_NONE,
        &resDesc,
        D3D12_RESOURCE_STATE_GENERIC_READ,
        nullptr,
        IID_PPV_ARGS(&m_ObjectConstantBuffer)));

    ThrowIfFailed(m_ObjectConstantBuffer->Map(0, nullptr,
        reinterpret_cast<void**>(&m_ObjectCBMappedData)));

    CreateParticleDrawCB();
}

void RenderSystem::CreateParticleDrawCB()
{
    ID3D12Device* device = GetDevice();
    if (!device) return;

    struct ParticleDrawData { DirectX::XMFLOAT4X4 vp; DirectX::XMFLOAT2 screen; float pad[2]; };
    UINT cbSize = sizeof(ParticleDrawData);
    UINT alignedSize = (cbSize + 255) & ~255u;

    CD3DX12_HEAP_PROPERTIES heapProps(D3D12_HEAP_TYPE_UPLOAD);
    CD3DX12_RESOURCE_DESC resDesc = CD3DX12_RESOURCE_DESC::Buffer(alignedSize);

    if (m_ParticleDrawCB)
    {
        m_ParticleDrawCB->Release();
        m_ParticleDrawCB = nullptr;
        m_ParticleDrawCBMappedData = nullptr;
    }

    ThrowIfFailed(device->CreateCommittedResource(
        &heapProps,
        D3D12_HEAP_FLAG_NONE,
        &resDesc,
        D3D12_RESOURCE_STATE_GENERIC_READ,
        nullptr,
        IID_PPV_ARGS(&m_ParticleDrawCB)));

    ThrowIfFailed(m_ParticleDrawCB->Map(0, nullptr, reinterpret_cast<void**>(&m_ParticleDrawCBMappedData)));
}

void RenderSystem::SetRenderSceneFilter(Scene* scene)
{
	m_renderSceneFilter.push_back(scene);
}

void RenderSystem::ClearRenderSceneFilter()
{
	m_renderSceneFilter.clear();
}

ID3D12Resource* RenderSystem::CurrentBackBuffer()const
{
    return mSwapChainBuffer[mCurrBackBuffer];
}

ID3D12Resource* RenderSystem::GetSwapChainBuffer(int index) const
{
    return mSwapChainBuffer[index];
}

void RenderSystem::SetSwapChainBuffer(int index, ID3D12Resource* buffer)
{
    mSwapChainBuffer[index] = buffer;
}

ID3D12DescriptorHeap* RenderSystem::GetRtvHeap() const
{
    return mRtvHeap;
}

ID3D12DescriptorHeap* RenderSystem::GetDsvHeap() const
{
    return mDsvHeap;
}

ID3D12Resource* RenderSystem::GetDepthStencilBuffer() const
{
    return mDepthStencilBuffer;
}

ID3D12Resource* RenderSystem::GetObjectConstantBuffer() const
{
    return m_ObjectConstantBuffer;
}

void RenderSystem::SetDXGIFactory(IDXGIFactory4* factory)
{
    mdxgiFactory = factory;
}

D3D12_VIEWPORT RenderSystem::GetViewport() const
{
    return mScreenViewport;
}

D3D12_RECT RenderSystem::GetScissorRect() const
{
    return mScissorRect;
}

void RenderSystem::SetActiveCamera(Camera* cam)
{
    mActiveCamera = cam;
}

Camera* RenderSystem::GetActiveCamera() const
{
    return mActiveCamera;
}

GeometryFactory* RenderSystem::GetGeometryFactory() const
{
    return GeometryFactory::Get();
}

D3D12_CPU_DESCRIPTOR_HANDLE RenderSystem::CurrentBackBufferView()const
{
    return CD3DX12_CPU_DESCRIPTOR_HANDLE(
        mRtvHeap->GetCPUDescriptorHandleForHeapStart(),
        mCurrBackBuffer,
        mRtvDescriptorSize);
}

D3D12_CPU_DESCRIPTOR_HANDLE RenderSystem::DepthStencilView()const
{
    return mDsvHeap->GetCPUDescriptorHandleForHeapStart();
}

void RenderSystem::DrawCommon()
{
    ThrowIfFailed(mDirectCmdListAlloc->Reset());
    ThrowIfFailed(mCommandList->Reset(mDirectCmdListAlloc, nullptr));

    {
        GameManager* gm = GameManager::GetInstance();
        float dt = 0.0f;
        if (gm) dt = gm->GetDeltaTime().DeltaTime();

        if (auto pm = ParticleManager::GetPM())
        {
            pm->Update(mCommandList, dt);
        }
    }

    mCommandList->SetGraphicsRootSignature(m_globalRootSignature);

    LightManager& lightManager = GameManager::GetInstance()->GetLightManager();

    if (lightManager.GetLightCB())
    {
        mCommandList->SetGraphicsRootConstantBufferView(3, lightManager.GetLightCB()->GetGPUVirtualAddress());
    }

    lightManager.UpdateLightCB();

    auto cmdList = GetCommandList();

    CD3DX12_RESOURCE_BARRIER barrier1 = CD3DX12_RESOURCE_BARRIER::Transition(
        CurrentBackBuffer(),
        D3D12_RESOURCE_STATE_PRESENT,
        D3D12_RESOURCE_STATE_RENDER_TARGET);
    mCommandList->ResourceBarrier(1, &barrier1);

    mCommandList->RSSetViewports(1, &mScreenViewport);
    mCommandList->RSSetScissorRects(1, &mScissorRect);

    //Here to change clear color
    mCommandList->ClearRenderTargetView(CurrentBackBufferView(), Colors::Black, 0, nullptr);
    mCommandList->ClearDepthStencilView(DepthStencilView(), D3D12_CLEAR_FLAG_DEPTH | D3D12_CLEAR_FLAG_STENCIL, 1.0f, 0, 0, nullptr);

    D3D12_CPU_DESCRIPTOR_HANDLE rtv = CurrentBackBufferView();
    D3D12_CPU_DESCRIPTOR_HANDLE dsv = DepthStencilView();
    mCommandList->OMSetRenderTargets(1, &rtv, true, &dsv);

    Camera* camToUse = mActiveCamera ? mActiveCamera : &m_camera;
    Render(mCommandList, camToUse);
}

void RenderSystem::EndCommonDraw()
{
    CD3DX12_RESOURCE_BARRIER barrier2 = CD3DX12_RESOURCE_BARRIER::Transition(
        CurrentBackBuffer(), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
    mCommandList->ResourceBarrier(1, &barrier2);

    ThrowIfFailed(mCommandList->Close());
    ID3D12CommandList* cmdsLists[] = { mCommandList };
    mCommandQueue->ExecuteCommandLists(_countof(cmdsLists), cmdsLists);

    FlushCommandQueue();

    ThrowIfFailed(mSwapChain->Present(0, 0));

    mCurrentFence++;
    ThrowIfFailed(mCommandQueue->Signal(mFence, mCurrentFence));
    mFenceValues[mCurrBackBuffer] = mCurrentFence;

    mCurrBackBuffer = (mCurrBackBuffer + 1) % SwapChainBufferCount;

    FlushCommandQueue();
}

void RenderSystem::FlushCommandQueue()
{
    if (mCommandQueue == nullptr || mFence == nullptr)
    {
#if defined(_DEBUG) || defined(DEBUG)
        OutputDebugStringA("RenderSystem::FlushCommandQueue skipped: mCommandQueue or mFence is null\n");
#endif
        return;
    }

    mCurrentFence++;

    ThrowIfFailed(mCommandQueue->Signal(mFence, mCurrentFence));

    // Wait until the GPU has completed commands up to this fence point.
    if (mFence->GetCompletedValue() < mCurrentFence)
    {
        LPCWSTR name = nullptr;
        HANDLE eventHandle = CreateEventEx(nullptr, name, false, EVENT_ALL_ACCESS);

        ThrowIfFailed(mFence->SetEventOnCompletion(mCurrentFence, eventHandle));

        if (eventHandle != 0) {
            WaitForSingleObject(eventHandle, INFINITE);
            CloseHandle(eventHandle);
        }
    }
}


void RenderSystem::OnResize(UINT width, UINT height)
{
    ID3D12Device* device = GetDevice();

    WaitForFrame(mCurrBackBuffer);

    const UINT bbIndexToWait = mCurrBackBuffer;
    if (mFence->GetCompletedValue() < mFenceValues[bbIndexToWait])
    {
        HANDLE eventHandle = CreateEventEx(nullptr, nullptr, false, EVENT_ALL_ACCESS);
        ThrowIfFailed(mFence->SetEventOnCompletion(mFenceValues[bbIndexToWait], eventHandle));

        if (eventHandle == 0) {
#if defined(_DEBUG) || defined(DEBUG)
            OutputDebugStringA("RenderSystem::OnResize failed: could not create event handle\n");
#endif
            return;
        }
        else {
            WaitForSingleObject(eventHandle, INFINITE);
            CloseHandle(eventHandle);
        }
    }

    auto cmdList = GetCommandList();
    auto cmdQueue = GetCommandQueue();

    ThrowIfFailed(cmdList->Reset(GetCommandAllocator(), nullptr));

    // Release previous buffers
    for (int i = 0; i < SwapChainBufferCount; ++i) {
        if (mSwapChainBuffer[i]) {
            mSwapChainBuffer[i]->Release();
            mSwapChainBuffer[i] = nullptr;
        }
    }

    if (mDepthStencilBuffer) {
        mDepthStencilBuffer->Release();
        mDepthStencilBuffer = nullptr;
    }

    // Resize swap chain
    ThrowIfFailed(mSwapChain->ResizeBuffers(
        SwapChainBufferCount,
        width, height,
        mBackBufferFormat,
        DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH));

    mCurrBackBuffer = 0;

    CD3DX12_CPU_DESCRIPTOR_HANDLE rtvHeapHandle(mRtvHeap->GetCPUDescriptorHandleForHeapStart());
    for (UINT i = 0; i < SwapChainBufferCount; ++i) {
        ThrowIfFailed(mSwapChain->GetBuffer(i, IID_PPV_ARGS(&mSwapChainBuffer[i])));
        device->CreateRenderTargetView(mSwapChainBuffer[i], nullptr, rtvHeapHandle);
        rtvHeapHandle.Offset(1, mRtvDescriptorSize);
    }

    D3D12_RESOURCE_DESC depthDesc = {};
    depthDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    depthDesc.Width = width;
    depthDesc.Height = height;
    depthDesc.MipLevels = 1;
    depthDesc.DepthOrArraySize = 1;
    depthDesc.Format = DXGI_FORMAT_R24G8_TYPELESS;
    depthDesc.SampleDesc.Count = m4xMsaaState ? 4u : 1u;
    depthDesc.SampleDesc.Quality = m4xMsaaState ? (m4xMsaaQuality - 1) : 0;
    depthDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
    depthDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

    D3D12_CLEAR_VALUE optClear = {};
    optClear.Format = mDepthStencilFormat;
    optClear.DepthStencil.Depth = 1.0f;
    optClear.DepthStencil.Stencil = 0;

    CD3DX12_HEAP_PROPERTIES heapProps(D3D12_HEAP_TYPE_DEFAULT);

    ThrowIfFailed(device->CreateCommittedResource(
        &heapProps,
        D3D12_HEAP_FLAG_NONE,
        &depthDesc,
        D3D12_RESOURCE_STATE_COMMON,
        &optClear,
        IID_PPV_ARGS(&mDepthStencilBuffer)));

    D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
    dsvDesc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
    dsvDesc.Format = mDepthStencilFormat;
    dsvDesc.Texture2D.MipSlice = 0;
    device->CreateDepthStencilView(mDepthStencilBuffer, &dsvDesc, mDsvHeap->GetCPUDescriptorHandleForHeapStart());

    // Transition depth buffer and execute
    CD3DX12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Transition(
        mDepthStencilBuffer,
        D3D12_RESOURCE_STATE_COMMON,
        D3D12_RESOURCE_STATE_DEPTH_WRITE);
    cmdList->ResourceBarrier(1, &barrier);

    ThrowIfFailed(cmdList->Close());
    ID3D12CommandList* cmds[] = { cmdList };
    cmdQueue->ExecuteCommandLists(_countof(cmds), cmds);

    FlushCommandQueue();

    // Update viewport/scissor owned par RenderSystem
    mScreenViewport.TopLeftX = 0.0f;
    mScreenViewport.TopLeftY = 0.0f;
    mScreenViewport.Width = static_cast<float>(width);
    mScreenViewport.Height = static_cast<float>(height);
    mScreenViewport.MinDepth = 0.0f;
    mScreenViewport.MaxDepth = 1.0f;

    mScissorRect = { 0, 0, static_cast<LONG>(width), static_cast<LONG>(height) };
}

// Ajouté : helper pour transformer une AABB locale en AABB monde
void RenderSystem::ComputeWorldAABBFromLocal(const XMFLOAT3& localMin, const XMFLOAT3& localMax, const XMMATRIX& world, XMFLOAT3& outMin, XMFLOAT3& outMax) const
{
    // 8 coins de l'AABB locale
    XMFLOAT3 corners[8] = {
        { localMin.x, localMin.y, localMin.z },
        { localMax.x, localMin.y, localMin.z },
        { localMin.x, localMax.y, localMin.z },
        { localMax.x, localMax.y, localMin.z },
        { localMin.x, localMin.y, localMax.z },
        { localMax.x, localMin.y, localMax.z },
        { localMin.x, localMax.y, localMax.z },
        { localMax.x, localMax.y, localMax.z }
    };

    // Transforme chaque coin et calcule min/max
    XMVECTOR t = XMVector3TransformCoord(XMLoadFloat3(&corners[0]), world);
    XMFLOAT3 first; XMStoreFloat3(&first, t);
    XMFLOAT3 mn = first;
    XMFLOAT3 mx = first;

    for (int i = 1; i < 8; ++i)
    {
        XMVECTOR v = XMVector3TransformCoord(XMLoadFloat3(&corners[i]), world);
        XMFLOAT3 fv; XMStoreFloat3(&fv, v);
        mn.x = XMMin(mn.x, fv.x); mn.y = XMMin(mn.y, fv.y); mn.z = XMMin(mn.z, fv.z);
        mx.x = XMMax(mx.x, fv.x); mx.y = XMMax(mx.y, fv.y); mx.z = XMMax(mx.z, fv.z);
    }

    outMin = mn;
    outMax = mx;
}

bool RenderSystem::AABBIntersectsFrustum(const XMFLOAT3& mn, const XMFLOAT3& mx, const XMFLOAT4 planes[6]) const
{
    for (int i = 0; i < 6; ++i)
    {
        const XMFLOAT4& pl = planes[i];

        XMFLOAT3 p;
        p.x = (pl.x >= 0.0f) ? mx.x : mn.x;
        p.y = (pl.y >= 0.0f) ? mx.y : mn.y;
        p.z = (pl.z >= 0.0f) ? mx.z : mn.z;

        float dist = pl.x * p.x + pl.y * p.y + pl.z * p.z + pl.w;
        if (dist < 0.0f)
            return false;
    }
    return true;
}

RenderSystem::~RenderSystem()
{
    if (mCommandQueue && mFence)
    {
        mCurrentFence++;
        HRESULT hr = mCommandQueue->Signal(mFence, mCurrentFence);
        if (SUCCEEDED(hr))
        {
            if (mFence->GetCompletedValue() < mCurrentFence)
            {
                HANDLE eventHandle = CreateEventEx(nullptr, nullptr, false, EVENT_ALL_ACCESS);
                if (eventHandle)
                {
                    mFence->SetEventOnCompletion(mCurrentFence, eventHandle);
                    WaitForSingleObject(eventHandle, INFINITE);
                    CloseHandle(eventHandle);
                }
            }
        }
    }

    for (int i = 0; i < SwapChainBufferCount; ++i)
    {
        if (mSwapChainBuffer[i])
        {
            mSwapChainBuffer[i]->Release();
            mSwapChainBuffer[i] = nullptr;
        }
    }

    if (mDepthStencilBuffer) { mDepthStencilBuffer->Release(); mDepthStencilBuffer = nullptr; }

    if (m_ObjectConstantBuffer) { m_ObjectConstantBuffer->Release(); m_ObjectConstantBuffer = nullptr; }

    if (mCommandList) { mCommandList->Release(); mCommandList = nullptr; }
    if (mDirectCmdListAlloc) { mDirectCmdListAlloc->Release(); mDirectCmdListAlloc = nullptr; }
    if (mCommandQueue) { mCommandQueue->Release(); mCommandQueue = nullptr; }
    if (mFence) { mFence->Release(); mFence = nullptr; }

    if (mRtvHeap) { mRtvHeap->Release(); mRtvHeap = nullptr; }
    if (mDsvHeap) { mDsvHeap->Release(); mDsvHeap = nullptr; }

    if (mSwapChain) { mSwapChain->Release(); mSwapChain = nullptr; }

    if (m_globalRootSignature) { m_globalRootSignature->Release(); m_globalRootSignature = nullptr; }
}

void RenderSystem::OnUIVertexBufferReallocated(ID3D12Resource* newSharedVB)
{
    // Stocker la nouvelle ressource partagée
    //m_UIVertexBuffer = newSharedVB;

    //// Parcourir tous les composants Sprite/Text/Button et leur demander de mettre à jour leur VBView
    //for (auto* sprite : m_allUISprites)
    //{
    //    sprite->UpdateVertexBufferView(m_UIVertexBuffer);
    //}
    //for (auto* text : m_allUIText)
    //{
    //    text->UpdateVertexBufferView(m_UIVertexBuffer);
    //}
    // ...
}
void RenderSystem::WaitForFrame(int frameIndex)
{
    if (frameIndex < 0) return;
    UINT idx = static_cast<UINT>(frameIndex);
    if (idx >= static_cast<UINT>(SwapChainBufferCount))
        idx %= static_cast<UINT>(SwapChainBufferCount);

    UINT64 fenceValue = mFenceValues[idx];
    WaitForFenceValue(fenceValue);
}

void RenderSystem::WaitForFrame(UINT frameIndex)
{
    UINT idx = frameIndex;
    if (idx >= static_cast<UINT>(SwapChainBufferCount))
        idx %= static_cast<UINT>(SwapChainBufferCount);

    UINT64 fenceValue = mFenceValues[idx];
    WaitForFenceValue(fenceValue);
}

void RenderSystem::InitializeDeviceResources(UINT descriptorCount)
{
    ID3D12Device* device = m_Device ? m_Device : md3dDevice;
    if (!device)
    {
#if defined(_DEBUG) || defined(DEBUG)
        OutputDebugStringA("RenderSystem::InitializeDeviceResources failed: device is null\n");
#endif
        return;
    }

    // Ensure descriptor heap exists
    if (m_Heap.GetHeap() == nullptr)
    {
        m_Heap.Create(device, descriptorCount);
    }

    // Build root signature (same layout as used elsewhere)
    CD3DX12_DESCRIPTOR_RANGE texTable;
    texTable.Init(D3D12_DESCRIPTOR_RANGE_TYPE_SRV, 16, 0);

    CD3DX12_DESCRIPTOR_RANGE particleRange;
    particleRange.Init(D3D12_DESCRIPTOR_RANGE_TYPE_SRV, 1, 16);

    CD3DX12_ROOT_PARAMETER rootParams[5];
    rootParams[0].InitAsConstantBufferView(0);
    rootParams[1].InitAsDescriptorTable(1, &texTable, D3D12_SHADER_VISIBILITY_PIXEL);
    rootParams[2].InitAsConstantBufferView(1);
    rootParams[3].InitAsConstantBufferView(2);
    rootParams[4].InitAsDescriptorTable(1, &particleRange, D3D12_SHADER_VISIBILITY_ALL);

    CD3DX12_STATIC_SAMPLER_DESC samplerDesc(
        0,                                    // shaderRegister = s0
        D3D12_FILTER_ANISOTROPIC,             // filter
        D3D12_TEXTURE_ADDRESS_MODE_WRAP,      // addressU
        D3D12_TEXTURE_ADDRESS_MODE_WRAP,      // addressV
        D3D12_TEXTURE_ADDRESS_MODE_WRAP);     // addressW

    CD3DX12_ROOT_SIGNATURE_DESC rootSigDesc;
    rootSigDesc.Init(_countof(rootParams), rootParams, 1, &samplerDesc,
                     D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT);

    ID3DBlob* serializedRootSig = nullptr;
    ID3DBlob* errorBlob = nullptr;
    HRESULT hr = D3D12SerializeRootSignature(
        &rootSigDesc,
        D3D_ROOT_SIGNATURE_VERSION_1,
        &serializedRootSig,
        &errorBlob);

    if (errorBlob)
    {
#if defined(_DEBUG) || defined(DEBUG)
        OutputDebugStringA(static_cast<char*>(errorBlob->GetBufferPointer()));
#endif
        errorBlob->Release();
        errorBlob = nullptr;
    }

    ThrowIfFailed(hr);

    ThrowIfFailed(device->CreateRootSignature(
        0,
        serializedRootSig->GetBufferPointer(),
        serializedRootSig->GetBufferSize(),
        IID_PPV_ARGS(&m_globalRootSignature)));

    if (serializedRootSig)
    {
        serializedRootSig->Release();
        serializedRootSig = nullptr;
    }

    // Create per-object constant buffer
    CreateConstantBuffer();
}

void RenderSystem::WaitForFenceValue(UINT64 value)
{
    if (!mFence)
    {
#if defined(_DEBUG) || defined(DEBUG)
        OutputDebugStringA("RenderSystem::WaitForFenceValue skipped: mFence is null\n");
#endif
        return;
    }

    if (mFence->GetCompletedValue() < value)
    {
        HANDLE eventHandle = CreateEventEx(nullptr, nullptr, false, EVENT_ALL_ACCESS);
        if (eventHandle == 0)
        {
#if defined(_DEBUG) || defined(DEBUG)
            OutputDebugStringA("RenderSystem::WaitForFenceValue failed: could not create event handle\n");
#endif
            return;
        }

        // Demande au fence de signaler l'événement quand la GPU atteint 'value'
        ThrowIfFailed(mFence->SetEventOnCompletion(value, eventHandle));

        // Bloque le thread jusqu'à l'événement
        WaitForSingleObject(eventHandle, INFINITE);
        CloseHandle(eventHandle);
    }
}

// -----------------------------------------------------------------------------
// Helper pour extraire les plans du frustum à partir d'une matrice ViewProj
// -----------------------------------------------------------------------------
void ComputeFrustumPlanes(const DirectX::XMMATRIX& viewProj, DirectX::XMFLOAT4 planes[6])
{
    using namespace DirectX;
    // Extraction des plans du frustum (ordre : gauche, droite, haut, bas, proche, loin)
    XMFLOAT4X4 m;
    XMStoreFloat4x4(&m, viewProj);

    // Left
    planes[0].x = m._14 + m._11;
    planes[0].y = m._24 + m._21;
    planes[0].z = m._34 + m._31;
    planes[0].w = m._44 + m._41;

    // Right
    planes[1].x = m._14 - m._11;
    planes[1].y = m._24 - m._21;
    planes[1].z = m._34 - m._31;
    planes[1].w = m._44 - m._41;

    // Top
    planes[2].x = m._14 - m._12;
    planes[2].y = m._24 - m._22;
    planes[2].z = m._34 - m._32;
    planes[2].w = m._44 - m._42;

    // Bottom
    planes[3].x = m._14 + m._12;
    planes[3].y = m._24 + m._22;
    planes[3].z = m._34 + m._32;
    planes[3].w = m._44 + m._42;

    // Near
    planes[4].x = m._13;
    planes[4].y = m._23;
    planes[4].z = m._33;
    planes[4].w = m._43;

    // Far
    planes[5].x = m._14 - m._13;
    planes[5].y = m._24 - m._23;
    planes[5].z = m._34 - m._33;
    planes[5].w = m._44 - m._43;

    // Normalisation des plans
    for (int i = 0; i < 6; ++i)
    {
        XMVECTOR v = XMVectorSet(planes[i].x, planes[i].y, planes[i].z, planes[i].w);
        XMVECTOR n = XMVector3Normalize(v);
        XMStoreFloat4(&planes[i], n);
    }
}