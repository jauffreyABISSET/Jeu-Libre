#pragma once
#include <d3d12.h>
#include <stdint.h>
#include <wrl.h>
#include "Struct.h"

struct Vertex;
class GeometryFactory;

class Geometry
{
public:
    Geometry() = default;
    ~Geometry() = default;

    const void Bind(ID3D12GraphicsCommandList* cmd);

    const uint32_t GetIndexCount();

    void DisposeUploaders();

    void SetLocalBounds(const XMFLOAT3& mn, const XMFLOAT3& mx) { m_localMin = mn; m_localMax = mx; }
    XMFLOAT3 GetLocalMin() const { return m_localMin; }
    XMFLOAT3 GetLocalMax() const { return m_localMax; }
    XMFLOAT3 GetLocalSize() const { return XMFLOAT3{ m_localMax.x - m_localMin.x, m_localMax.y - m_localMin.y, m_localMax.z - m_localMin.z }; }

	std::pair<XMFLOAT3, XMFLOAT3> GetBondingBox() { return { m_localMin, m_localMax }; }

	std::vector<XMFLOAT3> GetVerticesPos() const { return m_verticesPos; }
    std::vector<uint32_t> GetIndices() const { return m_indices; }

	void SetIndices(const std::vector<uint32_t> indices) { m_indices = indices; }
	void SetVerticesPos(const std::vector<XMFLOAT3> vertices) { m_verticesPos = vertices; }

    std::string GetName() const { return m_name; }
    void SetName(std::string name) { m_name = name; }
private:
    std::string m_name = "Geometry";
	std::vector<XMFLOAT3> m_verticesPos;

public:
    ID3D12Resource* m_vertexBuffer = nullptr;
    ID3D12Resource* m_indexBuffer = nullptr;

    D3D12_VERTEX_BUFFER_VIEW m_VBV{};
    D3D12_INDEX_BUFFER_VIEW  m_IBV{};

    uint32_t m_indexCount = 0;

    ID3D12Resource* m_vertexUploader = nullptr;
    ID3D12Resource* m_indexUploader = nullptr;

    XMFLOAT3 m_localMin{ 0.f, 0.f, 0.f };
    XMFLOAT3 m_localMax{ 0.f, 0.f, 0.f };

    void UpdateVertices(const Vertex* verts, uint32_t count);
	GeometryFactory* m_factory = nullptr;

private:
    std::vector<uint32_t> m_indices;
};
