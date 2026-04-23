#pragma once
#include <d3d12.h>
#include <vector>
#include "Struct.h"
#include "Material.h"


enum class PrimitiveType
{
	Cube,
	Sphere,
	Plane,
	Cylinder,
	Pyramid
};

struct MultiPart
{
	Geometry* geom = nullptr;
	XMFLOAT3 localOffset{ 0.f, 0.f, 0.f };
	XMFLOAT3 halfExtents{ 0.5f, 0.5f, 0.5f };
	XMFLOAT4 localRotation{ 0.f, 0.f, 0.f, 1.f };
	XMFLOAT3 worldPosition{ 0.f, 0.f, 0.f };
};

struct SubMesh
{
	std::string name;
	std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;
	std::unordered_map<uint64_t, uint32_t> cache;
	XMFLOAT3 position;
};

struct ParentMultiPart
{
	SubMesh subMesh;
	std::unordered_map<std::string, std::vector<MultiPart>> OBJ;
	XMFLOAT3 modelCenter{ 0.f, 0.f, 0.f };
};

class Geometry;

class GeometryFactory
{
	static std::string m_name;
	PrimitiveType m_primitiveType;

	static std::unordered_map<std::string, Geometry*> m_geometries;
	static std::pair<XMFLOAT3, XMFLOAT3> m_boundingBox ;

public:

	static GeometryFactory* Get();

    void Initialize();

	static Geometry* CreateCube(MaterialConstants constanMat = { {1.f, 1.f, 1.f, 1.f}, 0.5f, 0.5f });
    static Geometry* CreateSphere(MaterialConstants constanMat = { {1.f, 1.f, 1.f, 1.f}, 0.5f, 0.5f });
	static Geometry* CreatePlane(MaterialConstants constanMat = { {1.f, 1.f, 1.f, 1.f}, 0.5f, 0.5f });
	static Geometry* CreateCylinder(MaterialConstants constanMat = { {1.f, 1.f, 1.f, 1.f}, 0.5f, 0.5f });
    static Geometry* CreatePyramid(MaterialConstants constanMat = { {1.f, 1.f, 1.f, 1.f}, 0.5f, 0.5f });
	static Geometry* CreateCustom(Vertex* vertices, size_t vertexCount, uint32_t* indices, size_t indexCount, bool calculateNormals, bool dynamique = false);

	static Geometry* GetGeometry(PrimitiveType type, MaterialConstants constanMat = { {1.f, 1.f, 1.f, 1.f}, 0.5f, 0.5f });

	static Geometry* GetGeometryByName(const std::string& name);

	static Geometry* Bind(Geometry* geo, Vertex* vertices, size_t vertexCount, uint32_t* indices, size_t indexCount);

	static void RegisterOBJ(const std::string& name, const std::string& path);
	static std::vector<MultiPart> GetOBJ(const std::string& name);
	static bool HasOBJ(const std::string& name);

	std::pair<XMFLOAT3, XMFLOAT3> GetBoundingBox() const { return m_boundingBox; }
};