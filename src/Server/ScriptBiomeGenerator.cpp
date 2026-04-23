#include "pch.h"
#include "ScriptBiomeGenerator.h"
#include <Server/ScriptEventRooms.h>

void EventRoom(Entity* parent)
{
	parent->GetScript<ScriptEventRooms>()->ActivateEvent();
}

void ScriptBiomeGenerator::Init()
{

}

void ScriptBiomeGenerator::Update(float dt)
{
	
}

void ScriptBiomeGenerator::SetDifficultyLevel(int level)
{
	m_difficultyLevel = level;
}

void ScriptBiomeGenerator::SetTotalRooms(int total)
{
	m_totalRooms = total;
}

void ScriptBiomeGenerator::SetGridSize(int width, int height)
{
	gridSize = XMINT2(width, height);
	GenerateGrid();
	PlaceRooms();
}

Tile* ScriptBiomeGenerator::GetNeighbors(const Tile* tile)
{
    if (!tile || grid.empty() || grid[0].empty())
        return nullptr;

    XMINT2 directions[4] = {
        XMINT2(0, -1), // Up
        XMINT2(0, 1),  // Down
        XMINT2(-1, 0), // Left
        XMINT2(1, 0)   // Right
    };

    std::vector<Tile*> neighbors;
    neighbors.reserve(4);

    for (auto& dir : directions)
    {
        int newRow = tile->row + dir.y;
        int newCol = tile->col + dir.x;
        if (newRow >= 0 && newRow < static_cast<int>(grid.size()) &&
            newCol >= 0 && newCol < static_cast<int>(grid[0].size()))
        {
            if (!grid[newRow][newCol].occupied)
                neighbors.push_back(&grid[newRow][newCol]);
        }
    }

    if (neighbors.empty())
        return nullptr;

    int maxIndex = static_cast<int>(neighbors.size()) - 1;
    int randomIndex = Random::GetInt(0, maxIndex);
    return neighbors[randomIndex];
}

void ScriptBiomeGenerator::GenerateGrid()
{
    grid.clear();

    int totalRows = gridSize.y + m_difficultyLevel;
    int totalCols = gridSize.x + m_difficultyLevel;

    if (totalRows <= 0 || totalCols <= 0) return;

    grid.reserve(static_cast<size_t>(totalRows));

    for (int r = 0; r < totalRows; ++r)
    {
        std::vector<Tile> row;
        row.reserve(static_cast<size_t>(totalCols));

        for (int c = 0; c < totalCols; ++c)
        {
            Tile tile;
            tile.row = r;
            tile.col = c;
            tile.occupied = false;

            row.push_back(tile);
        }

        grid.push_back(std::move(row));
    }
}

void ScriptBiomeGenerator::PlaceRooms()
{
    nodes.clear();

    if (grid.empty() || grid[0].empty())
    {
        std::cerr << "[ScriptBiomeGenerator] PlaceRooms: grid is empty\n";
        return;
    }

    startPos.x = Random::GetInt(0, static_cast<int>(grid[0].size()) - 1);
    startPos.y = Random::GetInt(0, static_cast<int>(grid.size()) - 1);

    if (startPos.y < 0 || startPos.y >= static_cast<int>(grid.size()) ||
        startPos.x < 0 || startPos.x >= static_cast<int>(grid[0].size()))
    {
        std::cerr << "[ScriptBiomeGenerator] PlaceRooms: invalid startPos\n";
        return;
    }

    grid[startPos.y][startPos.x].occupied = true;

    int remainingRooms = m_totalRooms;

    nodes.emplace_back(grid[startPos.y][startPos.x], false);

    int safetyCounter = 0;
    const int maxAttempts = 100000;

    while (remainingRooms > 0 && safetyCounter++ < maxAttempts)
    {
        if (nodes.empty()) break;

        int index = Random::GetInt(0, static_cast<int>(nodes.size()) - 1);

        Tile* neighbor = nullptr;

        if (remainingRooms == 1)
        {
            Tile& base = nodes[index].data;
            int upRow = base.row - 1;
            int col = base.col;
            if (upRow >= 0 && upRow < static_cast<int>(grid.size()) &&
                col >= 0 && col < static_cast<int>(grid[0].size()) &&
                !grid[upRow][col].occupied)
            {
                neighbor = &grid[upRow][col];
            }
            else
            {
                int start = Random::GetInt(0, static_cast<int>(nodes.size()) - 1);
                for (int i = 0; i < static_cast<int>(nodes.size()); ++i)
                {
                    int idx = (start + i) % static_cast<int>(nodes.size());
                    Tile& cand = nodes[idx].data;
                    int candUp = cand.row - 1;
                    int candCol = cand.col;
                    if (candUp >= 0 && candUp < static_cast<int>(grid.size()) &&
                        candCol >= 0 && candCol < static_cast<int>(grid[0].size()) &&
                        !grid[candUp][candCol].occupied)
                    {
                        neighbor = &grid[candUp][candCol];
                        break;
                    }
                }
            }
        }
        else
        {
            neighbor = GetNeighbors(&nodes[index].data);
        }

        if (neighbor)
        {
            neighbor->occupied = true;
            nodes.emplace_back(*neighbor, false);
            --remainingRooms;
        }
        else
        {
            if (nodes.size() > 1)
            {
                nodes[index] = std::move(nodes.back());
                nodes.pop_back();
            }
            else
            {
                break;
            }
        }
    }

    if (safetyCounter >= maxAttempts)
        std::cerr << "[ScriptBiomeGenerator] PlaceRooms: reached max attempts, remainingRooms=" << remainingRooms << "\n";
}

void ScriptBiomeGenerator::GenerateRooms(int distanceBetweenRoom) 
{
	int id = 0;
	int totalNodes = static_cast<int>(nodes.size());

	for (auto& node : nodes)
	{
		if (node.data.occupied)
		{
			Entity* room = nullptr;
			if (id == totalNodes - 1)
			{
				GeometryFactory::RegisterOBJ(m_bossName, m_bossPath);
				room = m_pEntity->GetScene()->CreateOBJ(m_bossName, m_bossName);
				if (room) room->SetName(m_bossName);
			}
            else
            {
                room = m_pEntity->GetScene()->CreateOBJ(m_basicName, m_basicName);
                if (room) room->SetName(m_basicName);
            }

			float distanceToSpawn = 0;

			for (Entity* part : room->GetChildren()) 
            {
				if (part->GetName() == "Floor") {
					part->AddComponent<ComponentBoxCollider>();
					distanceToSpawn = part->GetComponent<ComponentBoxCollider>()->GetWorldSize().x * distanceBetweenRoom;
					part->RemoveComponent<ComponentBoxCollider>();
				}
			}

			room->m_transform.SetPosition(XMFLOAT3(node.data.col * distanceToSpawn, 0.0f, node.data.row * distanceToSpawn));

			room->AddScript<ScriptEventRooms>();

			AppServer* app = GameManager::GetInstance()->GetAppManager().GetAppInstance<AppServer>();

			room->AddComponent<ComponentEvent>()->SetTrigger(app->GetPlayerEntities());
			room->GetComponent<ComponentEvent>()->SetDistanceToTrigger(distanceToSpawn * 0.45);
            if (id == totalNodes - 1) {
                room->GetScript<ScriptEventRooms>()->SetSpecificIndex(7);
                node.type = room->GetScript<ScriptEventRooms>()->GetIndexRoom();
                room->GetComponent<ComponentEvent>()->SetEventEnter([this, room]() {EventRoom(room); }, 1);
            }
            else {
                room->GetComponent<ComponentEvent>()->SetEventEnter([this, room]() {EventRoom(room); }, 1);
                node.type = room->GetScript<ScriptEventRooms>()->GetIndexRoom();
            }

			for (Entity* part : room->GetChildren())
				if (part->GetName() != "Spawner")
					part->AddComponent<ComponentBoxCollider>();

			node.roomID = id;
			node.room = room;
			std::cerr << "[ScriptBiomeGenerator] Placed room at (" << node.data.row << ", " << node.data.col << ") with event index " << node.type
					  << (id == totalNodes - 1 ? " [BOSS]" : "") << "\n";

            if (id == 0) {
                AppServer* app = GameManager::GetInstance()->GetAppManager().GetAppInstance<AppServer>();
                for (auto& client : app->GetPlayers())
                    client.second.pawn->GetEntity()->m_transform.SetPosition(node.room->m_transform.GetPosition());
            }
            id++;
		}
	}
}

void ScriptBiomeGenerator::LinkRooms()
{
    for (auto& node : nodes)
    {
        if (!node.data.occupied || node.room == nullptr)
            continue;

        for (auto& otherNode : nodes)
        {
            if (&node == &otherNode) continue;
            if (!otherNode.data.occupied || otherNode.room == nullptr)
                continue;

            int drow = otherNode.data.row - node.data.row;
            int dcol = otherNode.data.col - node.data.col;
            int manhattan = std::abs(drow) + std::abs(dcol);

            if (manhattan != 1)
                continue;

            bool nodeIsBoss = node.room && node.room->GetName() == m_bossName;
            bool otherIsBoss = otherNode.room && otherNode.room->GetName() == m_bossName;

            if ((nodeIsBoss || otherIsBoss) && drow != -1)
            {
                continue;
            }

            if (dcol == 1)
            {
                for (Entity* part : node.room->GetChildren()) {
                    if (part->GetName() == "DoorEast") 
                    {
                        part->RemoveComponent<ComponentBoxCollider>();
                        part->SetActive(false);
                        break;
                    }
                }
                std::cerr << "[ScriptBiomeGenerator] Linked room at (" << node.data.row << ", " << node.data.col << ") to room at (" << otherNode.data.row << ", " << otherNode.data.col << ") in direction Right\n";
            }
            else if (dcol == -1)
            {
                for (Entity* part : node.room->GetChildren()) {
                    if (part->GetName() == "DoorWest")
                    { 
                        part->RemoveComponent<ComponentBoxCollider>();
                        part->SetActive(false); 
                        break; 
                    }
                }
                std::cerr << "[ScriptBiomeGenerator] Linked room at (" << node.data.row << ", " << node.data.col << ") to room at (" << otherNode.data.row << ", " << otherNode.data.col << ") in direction Left\n";
            }

            if (drow == 1)
            {
                for (Entity* part : node.room->GetChildren()) {
                    if (part->GetName() == "DoorSouth") 
                    {
                        part->RemoveComponent<ComponentBoxCollider>();
                        part->SetActive(false);
                        break;
                    }
                }
                std::cerr << "[ScriptBiomeGenerator] Linked room at (" << node.data.row << ", " << node.data.col << ") to room at (" << otherNode.data.row << ", " << otherNode.data.col << ") in direction Down\n";
            }
            else if (drow == -1)
            {
                for (Entity* part : node.room->GetChildren()) {
                    if (part->GetName() == "DoorNorth") 
                    {
                        part->RemoveComponent<ComponentBoxCollider>();
                        part->SetActive(false);
                        break;
                    }
                }
                std::cerr << "[ScriptBiomeGenerator] Linked room at (" << node.data.row << ", " << node.data.col << ") to room at (" << otherNode.data.row << ", " << otherNode.data.col << ") in direction Up\n";
            }
        }
    }
}

void ScriptBiomeGenerator::SetPathBasicForRoom(std::string room, std::string path)
{
    m_basicName = room;
    m_basicPath = path;
}

void ScriptBiomeGenerator::SetPathBossForRoom(std::string room, std::string path)
{
    m_bossName = room;
    m_bossPath = path;
}

void ScriptBiomeGenerator::GenerateBiome(int distanceBetweenRoom)
{
    GenerateGrid();
    PlaceRooms();
    GenerateRooms(distanceBetweenRoom);
    LinkRooms();

	m_map.reserve(nodes.size());

    for (const auto& node : nodes)
    {
        if (!node.data.occupied) continue;
        RoomNetData rd{};
        rd.pos = node.room->m_transform.GetPosition();

        for (int i = 0; i < 4; ++i)
        {
            rd.doorOpened[i] = false;
            rd.doorEventMsg[i] = static_cast<uint8_t>(NetMsg::Unknown);
        }

        if (node.room)
        {
            for (Entity* part : node.room->GetChildren())
            {
                const std::string& name = part->GetName();
                bool opened = (part->IsActive() == false);
                if (name == "DoorNorth")
                {
                    rd.doorOpened[0] = opened;
                    rd.doorEventMsg[0] = opened ? static_cast<uint8_t>(static_cast<NetMsg>(node.type)) : static_cast<uint8_t>(NetMsg::Unknown);
                }
                else if (name == "DoorEast")
                {
                    rd.doorOpened[1] = opened;
                    rd.doorEventMsg[1] = opened ? static_cast<uint8_t>(static_cast<NetMsg>(node.type)) : static_cast<uint8_t>(NetMsg::Unknown);
                }
                else if (name == "DoorSouth")
                {
                    rd.doorOpened[2] = opened;
                    rd.doorEventMsg[2] = opened ? static_cast<uint8_t>(static_cast<NetMsg>(node.type)) : static_cast<uint8_t>(NetMsg::Unknown);
                }
                else if (name == "DoorWest")
                {
                    rd.doorOpened[3] = opened;
                    rd.doorEventMsg[3] = opened ? static_cast<uint8_t>(static_cast<NetMsg>(node.type)) : static_cast<uint8_t>(NetMsg::Unknown);
                }
            }
        }

		m_map.push_back(rd);
    }
}

void ScriptBiomeGenerator::SendMap(NetMsg biome)
{
	AppServer* app = GameManager::GetInstance()->GetAppManager().GetAppInstance<AppServer>();
	app->BroadcastGenerationMap(biome, m_map);
}