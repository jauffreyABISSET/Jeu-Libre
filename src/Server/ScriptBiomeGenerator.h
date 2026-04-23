#pragma once

#include "Script.h"
#include <DirectXMath.h>
#include <vector>

struct Tile
{
	int row = 0;
	int col = 0;
	bool occupied = false;
};

template<typename T>
struct Node
{
	T data;
	bool visited = false;
	int type = -1;

	Entity* room;
	int roomID = -1;

	Node() = default;
	Node(const T& d, bool v) : data(d), visited(v) {}
};

class ScriptBiomeGenerator : public Script
{
public:
	ScriptBiomeGenerator() = default;
	virtual ~ScriptBiomeGenerator() = default;

	virtual void Init() override;
	virtual void Update(float dt) override;

	void SetDifficultyLevel(int level);
	void SetTotalRooms(int total);
	void SetGridSize(int width, int height);

	Tile* GetNeighbors(const Tile* tile);
	void GenerateGrid();
	void PlaceRooms();
	void GenerateRooms(int distanceBetweenRoom = 0);
	void LinkRooms();
	void SetPathBasicForRoom(std::string room, std::string path);
	void SetPathBossForRoom(std::string room, std::string path);
	void GenerateBiome(int distanceBetweenRoom = 0);

	void SendMap(NetMsg biome);

private:
	XMINT2 gridSize{ 0, 0 };
	XMINT2 startPos{ 0, 0 };

	std::vector<std::vector<Tile>> grid;
	std::vector<Node<Tile>> nodes;

	int m_totalRooms = 0;
	int m_difficultyLevel = 0;

	std::vector<RoomNetData> m_map;
	std::string m_basicName;
	std::string m_basicPath;
	std::string m_bossName;
	std::string m_bossPath;
};