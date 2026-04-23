#include "pch.h"
#include "Geometry.h"
#include <sstream>

const void Geometry::Bind(ID3D12GraphicsCommandList* cmd)
{
    if (!m_vertexBuffer || !m_indexBuffer || m_indexCount == 0)
    {
        OutputDebugStringA("DEBUG: Geometry::Bind - invalid geometry, skipping IA setup\n");
        return;
    }

    cmd->IASetVertexBuffers(0, 1, &m_VBV);
    cmd->IASetIndexBuffer(&m_IBV);
    cmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

const uint32_t Geometry::GetIndexCount()
{
    return m_indexCount;
}

void Geometry::DisposeUploaders()
{
    if (m_vertexUploader)
    {
        m_vertexUploader->Release();
        m_vertexUploader = nullptr;
    }
    if (m_indexUploader)
    {
        m_indexUploader->Release();
        m_indexUploader = nullptr;
    }
}

void Geometry::UpdateVertices(const Vertex* verts, uint32_t count)
{
    if (!m_vertexBuffer)
    {
        OutputDebugStringA("Geometry::UpdateVertices: no vertex buffer\n");
        return;
    }

    UINT8* mapped = nullptr;
    D3D12_RANGE readRange = { 0, 0 };
    HRESULT hr = m_vertexBuffer->Map(0, &readRange, reinterpret_cast<void**>(&mapped));
    if (FAILED(hr) || mapped == nullptr)
    {
        OutputDebugStringA("Geometry::UpdateVertices: Map failed\n");
        return;
    }

    memcpy(mapped, verts, sizeof(Vertex) * static_cast<size_t>(count));

    m_vertexBuffer->Unmap(0, nullptr);

    if (m_vertexBuffer && m_vertexBuffer->GetGPUVirtualAddress() != 0)
    {
        m_VBV.BufferLocation = m_vertexBuffer->GetGPUVirtualAddress();
        m_VBV.SizeInBytes = static_cast<UINT>(sizeof(Vertex) * static_cast<size_t>(count));
        m_VBV.StrideInBytes = static_cast<UINT>(sizeof(Vertex));
    }
    else
    {
        OutputDebugStringA("Geometry::UpdateVertices WARNING: GPU virtual address is 0 after update\n");
    }
}
