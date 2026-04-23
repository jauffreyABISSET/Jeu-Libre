#include "pch.h"
#include "ParticleManager.h"
#include "RenderSystem.h"
#include <d3dcompiler.h>
#include <Core/d3dx12.h>

#pragma comment(lib, "d3dcompiler.lib")

static ParticleManager* instance;

ParticleManager* ParticleManager::GetPM()
{
    if (!instance)
        instance = new ParticleManager();
    
    return instance;
}

ParticleManager::~ParticleManager()
{
    if (m_particleBufferDefault) { m_particleBufferDefault->Release(); m_particleBufferDefault = nullptr; }
    if (m_particleBufferUpload) { m_particleBufferUpload->Release(); m_particleBufferUpload = nullptr; }
    if (m_simParamsUpload) { m_simParamsUpload->Release(); m_simParamsUpload = nullptr; }
    if (m_rootSig) { m_rootSig->Release(); m_rootSig = nullptr; }
    if (m_computePso) { m_computePso->Release(); m_computePso = nullptr; }
    if (m_graphicsPso) { m_graphicsPso->Release(); m_graphicsPso = nullptr; }
}

void ParticleManager::Initialize(UINT maxParticles)
{
    if (m_maxParticles == maxParticles && m_particleBufferDefault) return;

    // Sanity clamp upper bound to something reasonable to avoid absurd requests
    const UINT kMinParticles = 256;
    UINT tryCount = 0;
    UINT desired = maxParticles;

    // clear any previous CPU-side containers/resources
    m_cpuParticles.clear();
    m_pendingSpawns.clear();
    m_expireTimes.clear();
    m_time = 0.0f;

    // Try allocating, if allocation fails reduce by half until success or min reached
    while (desired >= kMinParticles)
    {
        // release previous allocations if any
        if (m_particleBufferDefault) { m_particleBufferDefault->Release(); m_particleBufferDefault = nullptr; }
        if (m_particleBufferUpload) { m_particleBufferUpload->Release(); m_particleBufferUpload = nullptr; }
        if (m_simParamsUpload) { m_simParamsUpload->Release(); m_simParamsUpload = nullptr; }
        if (m_rootSig) { m_rootSig->Release(); m_rootSig = nullptr; }
        if (m_computePso) { m_computePso->Release(); m_computePso = nullptr; }
        if (m_graphicsPso) { m_graphicsPso->Release(); m_graphicsPso = nullptr; }

        try
        {
            m_maxParticles = desired;
            m_cpuParticles.clear();
            m_cpuParticles.reserve(m_maxParticles);
            m_pendingSpawns.clear();
            m_expireTimes.clear();

            // Ces fonctions utilisent ThrowIfFailed -> elles lanceront DxException en cas d'�chec,
            // on attrape plus bas et on retry avec une valeur plus petite.
            CreateBuffers();
            CreateDescriptorHeap();
            CreateRootSignatureAndState();

            // succ�s
            {
                char buf[256];
                std::snprintf(buf, sizeof(buf), "ParticleManager::Initialize - SUCCESS maxParticles=%u\n", m_maxParticles);
                OutputDebugStringA(buf);
            }
            return;
        }
        catch (const DxException& ex)
        {
            // log simple info (DxException::ToString() n'est pas accessible ici sans include additionnel)
            char buf[512];
            std::snprintf(buf, sizeof(buf),
                "ParticleManager::Initialize - allocation failed for %u particles (attempt %u). Reducing and retrying...\n",
                desired, ++tryCount);
            OutputDebugStringA(buf);

            // reduce target and retry
            desired = desired / 2;
        }
        catch (...)
        {
            OutputDebugStringA("ParticleManager::Initialize - unknown exception during allocation, reducing and retrying\n");
            desired = desired / 2;
        }
    }

    // If we reach here, allocation failed even for small sizes
    OutputDebugStringA("ParticleManager::Initialize - FAILED to allocate particle buffers (no viable size). Particle system disabled.\n");
    // keep m_maxParticles at 0 to indicate disabled state
    m_maxParticles = 0;
    m_cpuParticles.clear();
    m_pendingSpawns.clear();
    m_expireTimes.clear();
}

void ParticleManager::CreateBuffers()
{
    ID3D12Device* device = RenderSystem::Get().GetDevice();
    if (!device) return;

    UINT64 elementSize = sizeof(Particle);
    UINT64 totalSize = elementSize * m_maxParticles;

    // Default buffer (GPU) - UAV target
    {
        CD3DX12_HEAP_PROPERTIES heapDefault(D3D12_HEAP_TYPE_DEFAULT);
        CD3DX12_RESOURCE_DESC bufDesc = CD3DX12_RESOURCE_DESC::Buffer(totalSize, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        ThrowIfFailed(device->CreateCommittedResource(&heapDefault, D3D12_HEAP_FLAG_NONE, &bufDesc,
            D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&m_particleBufferDefault)));

        // track initial state
        m_particleBufferState = D3D12_RESOURCE_STATE_COMMON;
    }

    // Upload buffer used to copy initial data
    {
        CD3DX12_HEAP_PROPERTIES heapUpload(D3D12_HEAP_TYPE_UPLOAD);
        CD3DX12_RESOURCE_DESC uploadDesc = CD3DX12_RESOURCE_DESC::Buffer(totalSize);
        ThrowIfFailed(device->CreateCommittedResource(&heapUpload, D3D12_HEAP_FLAG_NONE, &uploadDesc,
            D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&m_particleBufferUpload)));
    }

    // constant buffer for sim params (upload)
    {
        CD3DX12_HEAP_PROPERTIES heapUpload(D3D12_HEAP_TYPE_UPLOAD);
        CD3DX12_RESOURCE_DESC cbDesc = CD3DX12_RESOURCE_DESC::Buffer((sizeof(SimParams) + 255) & ~255u);
        ThrowIfFailed(device->CreateCommittedResource(&heapUpload, D3D12_HEAP_FLAG_NONE, &cbDesc,
            D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&m_simParamsUpload)));
    }
}

void ParticleManager::CreateDescriptorHeap()
{
    ID3D12Device* device = RenderSystem::Get().GetDevice();
    if (!device) return;

    DescriptorHeap* globalHeap = RenderSystem::Get().GetHeap();
    if (!globalHeap)
    {
        return;
    }

    // Reserve two slots in the global heap (SRV + UAV)
    UINT startSlot = globalHeap->AllocateBlock(2);
    if (startSlot == UINT_MAX)
    {
        return;
    }

    ID3D12DescriptorHeap* rawGlobal = globalHeap->GetHeap();
    UINT descSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

    // compute CPU handles in global heap
    D3D12_CPU_DESCRIPTOR_HANDLE cpuStart = rawGlobal->GetCPUDescriptorHandleForHeapStart();
    cpuStart.ptr += static_cast<SIZE_T>(startSlot) * descSize;

    D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.ViewDimension = D3D12_SRV_DIMENSION_BUFFER;
    srvDesc.Format = DXGI_FORMAT_UNKNOWN;
    srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
    srvDesc.Buffer.FirstElement = 0;
    srvDesc.Buffer.NumElements = m_maxParticles;
    srvDesc.Buffer.StructureByteStride = sizeof(Particle);
    srvDesc.Buffer.Flags = D3D12_BUFFER_SRV_FLAG_NONE;

    // Create SRV in the global heap slot [startSlot]
    device->CreateShaderResourceView(m_particleBufferDefault, &srvDesc, cpuStart);

    // UAV in the next slot
    D3D12_CPU_DESCRIPTOR_HANDLE cpuUav = cpuStart;
    cpuUav.ptr += descSize;

    D3D12_UNORDERED_ACCESS_VIEW_DESC uavDesc = {};
    uavDesc.ViewDimension = D3D12_UAV_DIMENSION_BUFFER;
    uavDesc.Format = DXGI_FORMAT_UNKNOWN;
    uavDesc.Buffer.FirstElement = 0;
    uavDesc.Buffer.NumElements = m_maxParticles;
    uavDesc.Buffer.StructureByteStride = sizeof(Particle);
    uavDesc.Buffer.CounterOffsetInBytes = 0;
    uavDesc.Buffer.Flags = D3D12_BUFFER_UAV_FLAG_NONE;

    device->CreateUnorderedAccessView(m_particleBufferDefault, nullptr, &uavDesc, cpuUav);

    // Store GPU handles pointing inside the global heap
    D3D12_GPU_DESCRIPTOR_HANDLE gpuStart = rawGlobal->GetGPUDescriptorHandleForHeapStart();
    gpuStart.ptr += static_cast<SIZE_T>(startSlot) * descSize;
    m_srvGpu = gpuStart;

    D3D12_GPU_DESCRIPTOR_HANDLE gpuUav = gpuStart;
    gpuUav.ptr += descSize;
    m_uavGpu = gpuUav;

    // m_descriptorHeap remains null -> GetDescriptorHeap() returns nullptr so RenderSystem won't bind it.

    char buf[256];
    std::snprintf(buf, sizeof(buf), "ParticleManager::CreateDescriptorHeap - startSlot=%u srvGpu=0x%016llx uavGpu=0x%016llx\n",
        startSlot, static_cast<unsigned long long>(m_srvGpu.ptr), static_cast<unsigned long long>(m_uavGpu.ptr));
    OutputDebugStringA(buf);
}

void ParticleManager::CreateRootSignatureAndState()
{
    ID3D12Device* device = RenderSystem::Get().GetDevice();
    if (!device) return;

    // Root params: 0 = descriptor table (UAV), 1 = CBV (b0)
    CD3DX12_DESCRIPTOR_RANGE uavRange;
    uavRange.Init(D3D12_DESCRIPTOR_RANGE_TYPE_UAV, 1, 0);

    CD3DX12_ROOT_PARAMETER rootParams[2];
    rootParams[0].InitAsDescriptorTable(1, &uavRange, D3D12_SHADER_VISIBILITY_ALL);
    rootParams[1].InitAsConstantBufferView(0);

    CD3DX12_ROOT_SIGNATURE_DESC rootDesc;
    rootDesc.Init(_countof(rootParams), rootParams, 0, nullptr, D3D12_ROOT_SIGNATURE_FLAG_NONE);

    ID3DBlob* serialized = nullptr;
    ID3DBlob* err = nullptr;
    ThrowIfFailed(D3D12SerializeRootSignature(&rootDesc, D3D_ROOT_SIGNATURE_VERSION_1, &serialized, &err));
    if (err) {
        err->Release();
        err = nullptr;
    }
    ThrowIfFailed(device->CreateRootSignature(0, serialized->GetBufferPointer(), serialized->GetBufferSize(), IID_PPV_ARGS(&m_rootSig)));
    if (serialized) { serialized->Release(); serialized = nullptr; }

    // Compile compute shader
    ID3DBlob* csBlob = nullptr;
    err = nullptr;
    UINT compileFlags = D3DCOMPILE_OPTIMIZATION_LEVEL3;
#if defined(_DEBUG) || defined(DEBUG)
    compileFlags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

    D3D_SHADER_MACRO definesCS[] = { { "COMPUTE", "1" }, { nullptr, nullptr } };
    HRESULT hr = D3DCompileFromFile(
        L"../../Shaders/Shader.hlsl",
        definesCS,
        D3D_COMPILE_STANDARD_FILE_INCLUDE,
        "CSMain",
        "cs_5_0",
        compileFlags,
        0,
        &csBlob,
        &err);

    if (err) {
        err->Release();
        err = nullptr;
    }

    ThrowIfFailed(hr);

    // Create PSO
    D3D12_COMPUTE_PIPELINE_STATE_DESC psoDesc = {};
    psoDesc.pRootSignature = m_rootSig;
    psoDesc.CS.pShaderBytecode = csBlob->GetBufferPointer();
    psoDesc.CS.BytecodeLength = csBlob->GetBufferSize();
    psoDesc.Flags = D3D12_PIPELINE_STATE_FLAG_NONE;

    ThrowIfFailed(device->CreateComputePipelineState(&psoDesc, IID_PPV_ARGS(&m_computePso)));

    if (csBlob) { csBlob->Release(); csBlob = nullptr; }

    // --- Create a simple graphics PSO for rendering particles ---
    ID3DBlob* vsBlob = nullptr;
    ID3DBlob* psBlob = nullptr;
#if defined(_DEBUG) || defined(DEBUG)
    compileFlags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

    hr = D3DCompileFromFile(
        L"../../Shaders/Shader.hlsl",
        nullptr,
        D3D_COMPILE_STANDARD_FILE_INCLUDE,
        "VS_Particle",
        "vs_5_0",
        compileFlags,
        0,
        &vsBlob,
        &err);
    if (err) { err->Release(); err = nullptr; }
    ThrowIfFailed(hr);

    // Compile PS_Particle
    hr = D3DCompileFromFile(
        L"../../Shaders/Shader.hlsl",
        nullptr,
        D3D_COMPILE_STANDARD_FILE_INCLUDE,
        "PS_Particle",
        "ps_5_0",
        compileFlags,
        0,
        &psBlob,
        &err);
    if (err) { err->Release(); err = nullptr; }
    ThrowIfFailed(hr);

    // Build minimal graphics PSO (use RenderSystem global root signature for compatibility)
    D3D12_GRAPHICS_PIPELINE_STATE_DESC gpsDesc = {};
    ZeroMemory(&gpsDesc, sizeof(gpsDesc));
    gpsDesc.pRootSignature = RenderSystem::Get().GetRootSignature();
    gpsDesc.VS = { vsBlob->GetBufferPointer(), vsBlob->GetBufferSize() };
    gpsDesc.PS = { psBlob->GetBufferPointer(), psBlob->GetBufferSize() };
    gpsDesc.InputLayout = { nullptr, 0 };
    gpsDesc.RasterizerState = CD3DX12_RASTERIZER_DESC(D3D12_DEFAULT);
    // Enable alpha blending for particles
    D3D12_BLEND_DESC blendDesc = {};
    blendDesc.AlphaToCoverageEnable = FALSE;
    blendDesc.IndependentBlendEnable = FALSE;
    D3D12_RENDER_TARGET_BLEND_DESC rtBlend = {};
    rtBlend.BlendEnable = TRUE;
    rtBlend.LogicOpEnable = FALSE;
    rtBlend.SrcBlend = D3D12_BLEND_SRC_ALPHA;
    rtBlend.DestBlend = D3D12_BLEND_ONE;
    rtBlend.BlendOp = D3D12_BLEND_OP_ADD;
    rtBlend.SrcBlendAlpha = D3D12_BLEND_ONE;
    rtBlend.DestBlendAlpha = D3D12_BLEND_ZERO;
    rtBlend.BlendOpAlpha = D3D12_BLEND_OP_ADD;
    rtBlend.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
    blendDesc.RenderTarget[0] = rtBlend;
    gpsDesc.BlendState = blendDesc;
    // Depth/stencil: activer le test de profondeur pour que les particules soient occluses par la sc�ne
    D3D12_DEPTH_STENCIL_DESC dsDesc = {};
    dsDesc.DepthEnable = TRUE;                                      // <- ENABLE depth test
    dsDesc.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ZERO;           // <- no depth write (pour blending correct)
    dsDesc.DepthFunc = D3D12_COMPARISON_FUNC_LESS_EQUAL;           // <- standard depth test
    dsDesc.StencilEnable = FALSE;
    gpsDesc.DepthStencilState = dsDesc;
    gpsDesc.SampleMask = UINT_MAX;
    // IMPORTANT : utiliser topologie triangle (GS removed, we expand in VS via instancing)
    gpsDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    gpsDesc.NumRenderTargets = 1;
    gpsDesc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;
    gpsDesc.DSVFormat = DXGI_FORMAT_D24_UNORM_S8_UINT;
    gpsDesc.SampleDesc.Count = 1;

    ThrowIfFailed(device->CreateGraphicsPipelineState(&gpsDesc, IID_PPV_ARGS(&m_graphicsPso)));

    if (vsBlob) { vsBlob->Release(); vsBlob = nullptr; }
    if (psBlob) { psBlob->Release(); psBlob = nullptr; }
}

void ParticleManager::UploadPendingSpawns(ID3D12GraphicsCommandList* cmdList)
{
    // kept for compatibility but note: Update now handles combined upload of deletions + pending spawns.
    if (m_pendingSpawns.empty()) return;

    size_t startIndex = m_cpuParticles.size();

    for (auto& p : m_pendingSpawns)
    {
        if (m_cpuParticles.size() < m_maxParticles)
            m_cpuParticles.push_back(p);
    }
    size_t endIndex = m_cpuParticles.size();
    size_t newCount = endIndex - startIndex;

    m_pendingSpawns.clear();

    if (newCount == 0) return;

    UINT64 elementSize = sizeof(Particle);
    UINT64 copySize = elementSize * newCount;
    UINT64 dstOffset = elementSize * startIndex;

    // Map upload buffer and copy only the new subrange
    void* mapped = nullptr;
    CD3DX12_RANGE readRange(0, 0);
    ThrowIfFailed(m_particleBufferUpload->Map(0, &readRange, &mapped));
    memcpy(static_cast<uint8_t*>(mapped) + dstOffset, m_cpuParticles.data() + startIndex, copySize);
    m_particleBufferUpload->Unmap(0, nullptr);

    // Transition default -> COPY_DEST if needed (uses tracked state)
    {
        D3D12_RESOURCE_STATES beforeState = m_particleBufferState;
        if (beforeState != D3D12_RESOURCE_STATE_COPY_DEST)
        {
            CD3DX12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Transition(
                m_particleBufferDefault,
                beforeState,
                D3D12_RESOURCE_STATE_COPY_DEST);
            cmdList->ResourceBarrier(1, &barrier);
            m_particleBufferState = D3D12_RESOURCE_STATE_COPY_DEST;
        }
    }

    cmdList->CopyBufferRegion(m_particleBufferDefault, dstOffset, m_particleBufferUpload, dstOffset, copySize);

    // Transition COPY_DEST -> UNORDERED_ACCESS (ready for compute/UAV)
    {
        D3D12_RESOURCE_STATES beforeState = m_particleBufferState;
        if (beforeState != D3D12_RESOURCE_STATE_UNORDERED_ACCESS)
        {
            CD3DX12_RESOURCE_BARRIER barrier2 = CD3DX12_RESOURCE_BARRIER::Transition(
                m_particleBufferDefault,
                beforeState,
                D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
            cmdList->ResourceBarrier(1, &barrier2);
            m_particleBufferState = D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
        }
    }
}

void ParticleManager::Update(ID3D12GraphicsCommandList* cmdList, float dt)
{
    if (!cmdList || !m_computePso || !m_rootSig) return;

    // update internal time
    m_time += dt;

    // -----------------------------
    // 1) Remove expired particles (compact with swap-pop) BEFORE any GPU dispatch.
    //    Collect indices that got overwritten (swapped) so we can upload those slots.
    // -----------------------------
    std::vector<UINT> dirtyIndices;
    if (!m_cpuParticles.empty())
    {
        for (size_t i = 0; i < m_cpuParticles.size(); )
        {
            if (m_expireTimes[i] <= m_time)
            {
                size_t last = m_cpuParticles.size() - 1;
                if (i != last)
                {
                    // move last into i and mark i as dirty (needs upload)
                    m_cpuParticles[i] = m_cpuParticles[last];
                    m_expireTimes[i] = m_expireTimes[last];
                    dirtyIndices.push_back(static_cast<UINT>(i));
                }
                // remove last
                m_cpuParticles.pop_back();
                m_expireTimes.pop_back();
                // do not increment i, re-check swapped element
            }
            else
            {
                ++i;
            }
        }
    }

    // -----------------------------
    // 2) Append pending spawns to m_cpuParticles and record the new range to upload
    // -----------------------------
    size_t startIndex = m_cpuParticles.size();
    for (auto& p : m_pendingSpawns)
    {
        if (m_cpuParticles.size() < m_maxParticles)
        {
            m_cpuParticles.push_back(p);
            m_expireTimes.push_back(m_time + p.lifetime);
        }
        else
        {
            // no space, drop spawn
        }
    }
    size_t endIndex = m_cpuParticles.size();
    size_t newCount = (endIndex > startIndex) ? (endIndex - startIndex) : 0;

    // Clear pending spawns (we've consumed them)
    m_pendingSpawns.clear();

    // If nothing changed and no uploads required, skip upload and proceed to compute.
    if (dirtyIndices.empty() && newCount == 0)
    {
        // proceed to compute with existing GPU buffer state
    }
    else
    {
        // Map upload buffer once and copy both dirty single slots and the new appended block.
        UINT64 elementSize = sizeof(Particle);
        void* mapped = nullptr;
        CD3DX12_RANGE readRange(0, 0);
        ThrowIfFailed(m_particleBufferUpload->Map(0, &readRange, &mapped));

        // copy dirty slots
        for (UINT idx : dirtyIndices)
        {
            uint8_t* dst = static_cast<uint8_t*>(mapped) + static_cast<SIZE_T>(idx) * elementSize;
            memcpy(dst, &m_cpuParticles[idx], elementSize);
        }

        // copy new appended block
        if (newCount > 0)
        {
            UINT64 dstOffset = static_cast<UINT64>(startIndex) * elementSize;
            memcpy(static_cast<uint8_t*>(mapped) + dstOffset, m_cpuParticles.data() + startIndex, static_cast<size_t>(elementSize * newCount));
        }

        m_particleBufferUpload->Unmap(0, nullptr);

        // Transition default -> COPY_DEST if needed (uses tracked state)
        {
            D3D12_RESOURCE_STATES beforeState = m_particleBufferState;
            if (beforeState != D3D12_RESOURCE_STATE_COPY_DEST)
            {
                CD3DX12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Transition(
                    m_particleBufferDefault,
                    beforeState,
                    D3D12_RESOURCE_STATE_COPY_DEST);
                cmdList->ResourceBarrier(1, &barrier);
                m_particleBufferState = D3D12_RESOURCE_STATE_COPY_DEST;
            }
        }

        // Issue CopyBufferRegion for each dirty slot (single element) and for the appended block.
        for (UINT idx : dirtyIndices)
        {
            UINT64 dstOffset = static_cast<UINT64>(idx) * elementSize;
            cmdList->CopyBufferRegion(m_particleBufferDefault, dstOffset, m_particleBufferUpload, dstOffset, elementSize);
        }

        if (newCount > 0)
        {
            UINT64 dstOffset = static_cast<UINT64>(startIndex) * elementSize;
            UINT64 copySize = static_cast<UINT64>(elementSize) * newCount;
            cmdList->CopyBufferRegion(m_particleBufferDefault, dstOffset, m_particleBufferUpload, dstOffset, copySize);
        }

        // Transition COPY_DEST -> UNORDERED_ACCESS (ready for compute/UAV)
        {
            D3D12_RESOURCE_STATES beforeState = m_particleBufferState;
            if (beforeState != D3D12_RESOURCE_STATE_UNORDERED_ACCESS)
            {
                CD3DX12_RESOURCE_BARRIER barrier2 = CD3DX12_RESOURCE_BARRIER::Transition(
                    m_particleBufferDefault,
                    beforeState,
                    D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
                cmdList->ResourceBarrier(1, &barrier2);
                m_particleBufferState = D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
            }
        }
    }

    // -----------------------------
    // 3) Now update sim params and dispatch compute as before
    // -----------------------------
    SimParams params;
    params.dt = dt;
    params.count = static_cast<uint32_t>(m_cpuParticles.size());

    void* mappedCB = nullptr;
    CD3DX12_RANGE readRangeCB(0, 0);
    ThrowIfFailed(m_simParamsUpload->Map(0, &readRangeCB, &mappedCB));
    memcpy(mappedCB, &params, sizeof(params));
    m_simParamsUpload->Unmap(0, nullptr);

    // Ensure global descriptor heap (single CBV_SRV_UAV shader-visible heap) is bound.
    ID3D12DescriptorHeap* globalHeaps[] = { RenderSystem::Get().GetHeap()->GetHeap() };
    cmdList->SetDescriptorHeaps(_countof(globalHeaps), globalHeaps);

    // Bind PSO + root sig (compute)
    cmdList->SetPipelineState(m_computePso);
    cmdList->SetComputeRootSignature(m_rootSig);

    // Ensure buffer is in UNORDERED_ACCESS for compute
    {
        D3D12_RESOURCE_STATES beforeState = m_particleBufferState;
        if (beforeState != D3D12_RESOURCE_STATE_UNORDERED_ACCESS)
        {
            CD3DX12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Transition(
                m_particleBufferDefault,
                beforeState,
                D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
            cmdList->ResourceBarrier(1, &barrier);
            m_particleBufferState = D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
        }
    }

    // Bind UAV descriptor table (descriptor 0 is SRV we created, descriptor 1 is UAV)
    cmdList->SetComputeRootDescriptorTable(0, m_uavGpu);

    // Bind CBV at root param 1
    cmdList->SetComputeRootConstantBufferView(1, m_simParamsUpload->GetGPUVirtualAddress());

    // Dispatch
    UINT threads = 256;
    UINT groups = (params.count + threads - 1) / threads;
    if (groups > 0)
        cmdList->Dispatch(groups, 1, 1);

    if (params.count > 0) {
        CD3DX12_RESOURCE_BARRIER uavBarrier = CD3DX12_RESOURCE_BARRIER::UAV(nullptr);
        cmdList->ResourceBarrier(1, &uavBarrier);
    }

    // After compute/UAV, transition particle buffer to SRV state so VS can read it.
    {
        D3D12_RESOURCE_STATES beforeState = m_particleBufferState;
        if (beforeState != D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE)
        {
            CD3DX12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Transition(
                m_particleBufferDefault,
                beforeState,
                D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
            cmdList->ResourceBarrier(1, &barrier);
            m_particleBufferState = D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
        }
    }
}

// Ajoutez au d�but de Spawn() pour confirmer les valeurs re�ues
void ParticleManager::Spawn(const Particle& p)
{
    char buf[256];
    std::snprintf(buf, sizeof(buf), "ParticleManager::Spawn - pos=(%.2f,%.2f,%.2f) size=%.2f lifetime=%.2f color=(%.2f,%.2f,%.2f,%.2f)\n",
        p.pos.x, p.pos.y, p.pos.z, p.size, p.lifetime, p.color.x, p.color.y, p.color.z, p.color.w);
    OutputDebugStringA(buf);

    Particle safe = p;

    const float kMinSize = 1.0f;
    const float kMaxSize = 512.0f;
    if (safe.size < kMinSize) safe.size = kMinSize;
    if (safe.size > kMaxSize) safe.size = kMaxSize;

    // queue spawn � actually appended in Update (so we have correct expiry time based on m_time)
    m_pendingSpawns.push_back(safe);
}

void ParticleManager::Draw(ID3D12GraphicsCommandList* cmdList)
{
    if (!cmdList || !m_graphicsPso) return;

    UINT alive = static_cast<UINT>(m_cpuParticles.size());

    if (alive == 0) return;

    // 1) Bind descriptor heap(s)
    ID3D12DescriptorHeap* heaps[] = { RenderSystem::Get().GetHeap()->GetHeap() };
    cmdList->SetDescriptorHeaps(1, heaps);

    // 2) Set root signature (safe) then PSO
    cmdList->SetGraphicsRootSignature(RenderSystem::Get().GetRootSignature());
    cmdList->SetPipelineState(m_graphicsPso);

    // 3) Rebind particle draw constant buffer (root 0 : b0) so VS_Particle re�oit correct viewProj+screen
    D3D12_GPU_VIRTUAL_ADDRESS particleCBAddr = RenderSystem::Get().GetParticleDrawCBGPUAddress();
    if (particleCBAddr != 0)
    {
        cmdList->SetGraphicsRootConstantBufferView(0, particleCBAddr);
    }

    // 4) Rebind texture SRV table at root 1
    ID3D12DescriptorHeap* srvHeap = RenderSystem::Get().GetHeap()->GetHeap();
    if (srvHeap)
    {
        UINT descSize = RenderSystem::Get().GetDevice()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
        D3D12_GPU_DESCRIPTOR_HANDLE texTableGpu = srvHeap->GetGPUDescriptorHandleForHeapStart();
        cmdList->SetGraphicsRootDescriptorTable(1, texTableGpu);
    }

    // 5) Bind particle SRV table at root parameter 4 (t16)
    cmdList->SetGraphicsRootDescriptorTable(4, m_srvGpu);

    // 6) Set topology and draw
    cmdList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    cmdList->DrawInstanced(4, alive, 0, 0);

    // Debug CPU-side projection of first particle
    if (!m_cpuParticles.empty())
    {
        auto &p0 = m_cpuParticles[0];
        Camera* cam = RenderSystem::Get().GetActiveCamera();
        if (cam)
        {
            XMMATRIX view = cam->GetView();
            XMMATRIX proj = cam->GetProj();
            XMVECTOR posV = XMVectorSet(p0.pos.x, p0.pos.y, p0.pos.z, 1.0f);
            XMMATRIX viewProj = XMMatrixMultiply(view, proj);
            XMMATRIX viewProjT = XMMatrixTranspose(viewProj);
            XMVECTOR clip = XMVector4Transform(posV, viewProjT);
            XMFLOAT4 clipF; XMStoreFloat4(&clipF, clip);
            float w = clipF.w != 0.0f ? clipF.w : 1.0f;
            float ndcX = clipF.x / w;
            float ndcY = clipF.y / w;
            char buf[256];
            std::snprintf(buf, sizeof(buf),
                "ParticleManager::Draw - alive=%u first.pos=(%.2f,%.2f,%.2f) size=%.2f ndc=(%.2f,%.2f) w=%.2f\n",
                alive, p0.pos.x, p0.pos.y, p0.pos.z, p0.size, ndcX, ndcY, w);
            OutputDebugStringA(buf);
            if (ndcX < -1.0f || ndcX > 1.0f || ndcY < -1.0f || ndcY > 1.0f) {
                char buf2[128];
                std::snprintf(buf2, sizeof(buf2), "ParticleManager::Draw - first particle OFFSCREEN (ndc=(%.2f,%.2f))\n", ndcX, ndcY);
                OutputDebugStringA(buf2);
            } else {
                OutputDebugStringA("ParticleManager::Draw - first particle INSIDE frustum\n");
            }
        }
        else {
            OutputDebugStringA("ParticleManager::Draw - no active camera\n");
        }
    }
}