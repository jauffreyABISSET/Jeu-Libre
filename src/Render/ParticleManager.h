#pragma once
#include <d3d12.h>
#include <wrl.h>
#include <vector>
#include <DirectXMath.h>

class ParticleManager
{
public:
    struct Particle
    {
        DirectX::XMFLOAT3 pos;    // 12
        float pad0;               // 4  -> align 16
        DirectX::XMFLOAT3 vel;    // 12
        float pad1;               // 4
        float lifetime;           // 4
        float size;               // 4
        DirectX::XMFLOAT2 pad2;   // 8  -> align to 16
        DirectX::XMFLOAT4 color;  // 16
    };

    struct SimParams
    {
        float dt;
        uint32_t count;
        uint32_t _pad[2];
    };

public:
    static ParticleManager* GetPM();

    void Initialize(UINT maxParticles);

    ID3D12PipelineState* GetGraphicsPSO() const { return m_graphicsPso; }

    void Update(ID3D12GraphicsCommandList* cmdList, float dt);
    void Spawn(const Particle& p);
    void Draw(ID3D12GraphicsCommandList* cmdList);

    D3D12_GPU_DESCRIPTOR_HANDLE GetSRVGpuHandle() const { return m_srvGpu; }
    ID3D12DescriptorHeap* GetDescriptorHeap() const { return nullptr; }
    D3D12_GPU_VIRTUAL_ADDRESS GetSimParamsGpuAddress() const { return m_simParamsUpload ? m_simParamsUpload->GetGPUVirtualAddress() : 0; }
    UINT GetMaxParticles() const { return m_maxParticles; }
    UINT GetAliveCount() const { return static_cast<UINT>(m_cpuParticles.size()); }

private:
    ParticleManager() = default;
    ~ParticleManager();

    void CreateBuffers();
    void CreateDescriptorHeap();
    void CreateRootSignatureAndState();
    void UploadPendingSpawns(ID3D12GraphicsCommandList* cmdList);

private:
    UINT m_maxParticles = 0;
    std::vector<Particle> m_cpuParticles;            // all particles currently tracked on CPU side
    std::vector<Particle> m_pendingSpawns;           // spawn queue

    // expire times (seconds) aligned with m_cpuParticles: expireTime[i] is expiry for particle i
    std::vector<float> m_expireTimes;
    // internal time accumulator in seconds
    float m_time = 0.0f;

    // D3D resources
    ID3D12Resource* m_particleBufferDefault = nullptr;  // GPU default (UAV)
    ID3D12Resource* m_particleBufferUpload = nullptr;   // UPLOAD for initial data copying
    ID3D12Resource* m_simParamsUpload = nullptr;        // CB upload (per-frame)
    ID3D12DescriptorHeap* m_descriptorHeap = nullptr;   // kept for compatibility, not shader-visible
    D3D12_GPU_DESCRIPTOR_HANDLE m_srvGpu{};
    D3D12_CPU_DESCRIPTOR_HANDLE m_srvCpu{};
    D3D12_GPU_DESCRIPTOR_HANDLE m_uavGpu{};
    D3D12_CPU_DESCRIPTOR_HANDLE m_uavCpu{};

    D3D12_RESOURCE_STATES m_particleBufferState = D3D12_RESOURCE_STATE_COMMON;

    ID3D12RootSignature* m_rootSig = nullptr;
    ID3D12PipelineState* m_computePso = nullptr;
    ID3D12PipelineState* m_graphicsPso = nullptr;
};