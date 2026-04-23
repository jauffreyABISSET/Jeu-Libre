#include "pch.h"
#include "Lobby.h"
#include "Biome3.h"
#include "Biome1.h"

static std::vector<ServerPlayer*> s_pendingTransferToBiome3;

// Transfert récursif d'une entité et de son sous-arbre d'une scène à une autre.
// Désenregistre dans `from` et enregistre dans `to` chaque entité du sous-arbre.
static void TransferEntityRecursive(Scene* from, Scene* to, Entity* ent)
{
    if (!ent) return;
    if (from) from->UnregisterEntity(ent);
    if (to) to->RegisterEntity(ent);
    for (Entity* child : ent->GetChildren())
    {
        TransferEntityRecursive(from, to, child);
    }
}

void Lobby::Init()
{
    // ===== MONTAGNE =====
    Entity* map = CreateOBJ("Mountain", "LobbyMap");

    for (Entity* part : map->GetChildren())
        if (part->GetName().rfind("None_", 0) != 0)
            part->AddComponent<ComponentBoxCollider>();

    // ===== HOUSE1 =====
    Entity* house1 = CreateOBJ("House1", "Houses");

    house1->m_transform.SetWorldRotation(XMFLOAT4(0.f, cos(45), 0.f, cos(45)));

    for (Entity* part : house1->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));

            part->AddComponent<ComponentBoxCollider>();
        }
    }

    // ===== HOUSE2 =====
    Entity* house2 = CreateOBJ("House2", "Houses");

    house2->m_transform.SetWorldRotation(XMFLOAT4(0.f, cos(90), 0.f, cos(90)));

    for (Entity* part : house2->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));

            if (part->GetName() == "Stairs_") {
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));
                part->m_transform.SetScale(1.f, 1.5f, 0.5f);
            }

            part->AddComponent<ComponentBoxCollider>();
        }
    }

    //// ===== HOUSE3 =====
    Entity* house3 = CreateOBJ("House3", "Houses");

    house3->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house3->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName().rfind("Roof_Left", 0) == 0)
                part->m_transform.SetLocalRotation(XMFLOAT4(0.7071f * 2, 0.f, 0.f, 0.7071f));

            part->AddComponent<ComponentBoxCollider>();
        }
    }

    //// ===== HOUSE4 =====
    Entity* house4 = CreateOBJ("House4", "Houses");

    house4->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house4->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.0f, 0.0f, 0.7071f * 2, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.0f, 0.f, -0.7071f * 2, 0.7071f));

            part->AddComponent<ComponentBoxCollider>();
        }
    }

    //// ===== HOUSE5 =====
    Entity* house5 = CreateOBJ("House5", "Houses");

    house5->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house5->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.7071f * 2, 0.f, 0.f, 0.7071f));

            part->AddComponent<ComponentBoxCollider>();
        }
    }

    //// ===== HOUSE6 =====
    Entity* house6 = CreateOBJ("House6", "Houses");

    house6->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house6->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.f, 0.f, -0.7071f * 2, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.f, 0.f, 0.7071f * 2, 0.7071f));

            part->AddComponent<ComponentBoxCollider>();
        }
    }

    //// ===== HOUSE7 =====
    Entity* house7 = CreateOBJ("House7", "Houses");

    house7->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house7->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.f, 0.f, 0.7071f * 2, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.f, 0.f, -0.7071f * 2, 0.7071f));

            part->AddComponent<ComponentBoxCollider>();
        }
    }

    //// ===== HOUSE8 =====
    Entity* house8 = CreateOBJ("House8", "Houses");

    house8->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house8->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName() == "Stairs_") {
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));
                part->m_transform.SetScale(1.f, 1.5f, 0.5f);
            }

            part->AddComponent<ComponentBoxCollider>();
        }
    }

    // ===== PUITS =====
    Entity* well = CreateOBJ("Well", "Well");

    for (Entity* part : well->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            part->AddComponent<ComponentBoxCollider>();
        }
    }

    // ===== LAMPADAIRE =====
    GeometryFactory::RegisterOBJ("Lampadaire", "../../res/OBJ/Environment/Lampadaire2.obj");
    Entity* lampadaire = CreateOBJ("Lampadaire", "Well");

    for (Entity* part : lampadaire->GetChildren())
        if (part->GetName().rfind("None_", 0) != 0)
            part->AddComponent<ComponentBoxCollider>();

    // ===== ARBRE =====
    CreateOBJ("Trees", "Tree");

    for (Entity* part : CreateOBJ("Trees", "Tree")->GetChildren())
        if (part->GetName().rfind("Leaf_", 0) != 0)
            part->AddComponent<ComponentBoxCollider>();

    // ===== BORDURE =====
    Entity* border = CreateOBJ("Border", "LobbyMap");

    for (Entity* part : border->GetChildren())
        if (part->GetName().rfind("None_", 0) != 0)
            part->AddComponent<ComponentBoxCollider>();

    // ===== PORTAL =====
    Entity* portal = CreateOBJ("Portal", "Portal");

    for (Entity* part : portal->GetChildren())
    {
        if (part->GetName().rfind("SoclePortal", 0) != 0)
        {
            part->AddComponent<ComponentBoxCollider>();
        }
    }

    // ====== STATUE ======
    Entity* statue = CreateOBJ("Statue", "Statue");

    for (Entity* part : statue->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            part->AddComponent<ComponentBoxCollider>();
        }
    }

    // ====== SkillTree ======
    Entity* skillTree = CreateOBJ("SkillTree", "Trees");

    for (Entity* part : skillTree->GetChildren())
     {
         if (part->GetName().rfind("None_", 0) != 0)
         {
             part->AddComponent<ComponentBoxCollider>();
         }
    }

    // ===== MOON =====
    GeometryFactory::RegisterOBJ("Moon", "../../res/OBJ/Environment/Moon.obj");
    Entity* moon = CreateOBJ("Moon", "Moon");
}

void Lobby::Update(const GameTimer& gt)
{
    //if (!s_pendingTransferToBiome3.empty())
    //{
    //    SceneManager& sm = GameManager::GetInstance()->GetSceneManager();
    //    Biome3* biome3 = sm.GetScene<Biome3>();
    //    if (biome3)
    //    {
    //        for (ServerPlayer* sp : s_pendingTransferToBiome3)
    //        {
    //            if (!sp || !sp->pawn || !sp->pawn->GetEntity()) continue;
    //            Entity* pawnEnt = sp->pawn->GetEntity();

    //            pawnEnt->m_transform.SetPosition(0.0f, 2.0f, 0.0f);

    //            Scene* prev = sm.GetSceneOfEntity(pawnEnt);
    //            if (prev && prev != sm.GetScene<Biome3>()) {
    //                // Transfer pawn and all children recursively so colliders follow the pawn
    //                TransferEntityRecursive(prev, biome3, pawnEnt);

    //                // no-op: server-side we don't need to re-init client scripts
    //            }

    //            biome3->AddPlayerReference(sp);
    //        }
    //    }
    //    s_pendingTransferToBiome3.clear();
    //}
}

void Lobby::Draw(const GameTimer& gt)
{
}

void Lobby::AddPlayerReference(ServerPlayer* player)
{
    if (!player) return;
    m_players.emplace(player->id, player);
    m_lastInputTime[player->id] = std::chrono::steady_clock::now();
}

void Lobby::NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort)
{
    if (!data || size == 0) return;

    static std::unordered_map<uint32_t, uint32_t> s_lastInputSeq;

    Bousk::SerializerNetwork::DeserializerNetwork d(data, size);

    Bousk::uint8 rawType;
    if (!d.read(rawType)) {
        return;
    }

    NetMsg type = static_cast<NetMsg>(rawType);

    if (type == NetMsg::Input)
    {
        uint32 id = 0;
        uint32 seq = 0;
        std::string rawStateStr;
        XMFLOAT4 quat = XMFLOAT4(0.f, 0.f, 0.f, 1.f);

        if (!d.read(id)) return;
        if (!d.read(seq)) return;
        if (!d.read(rawStateStr)) return;
        if (!d.read(quat)) return;

        std::vector<uint8> rawState(rawStateStr.begin(), rawStateStr.end());

        auto itSeq = s_lastInputSeq.find(id);
        if (itSeq != s_lastInputSeq.end() && seq <= itSeq->second) {
            return;
        }

        s_lastInputSeq[id] = seq;

        auto itPlayer = m_players.find(id);
        if (itPlayer == m_players.end()) { return; }

        if (rawState.empty()) return;

        std::vector<PlayerState> state;
        state.reserve(rawState.size());

        for (size_t i = 0; i < rawState.size(); ++i)
        {
            Bousk::uint8 b = rawState[i];
            PlayerState ps = static_cast<PlayerState>(b);

            state.push_back(ps);
        }

        m_lastInputTime[id] = std::chrono::steady_clock::now();

        auto it = m_players.find(id);
        if (it != m_players.end())
        {
            it->second->lastInput = state;
            it->second->pawn->GetEntity()->GetScript<scriptApplyInput>()->ApplyInput(state, quat);
        }
    }

    // ================= SWITCH SCENE =================
    if (type == NetMsg::SwitchScene)
    {
        Bousk::uint8 sceneType;
        if (!d.read(sceneType)) return;

        // On envoie tout sur le main thread
        GameManager::GetInstance()->GetSceneManager().EnqueueAction(
            [this, sceneType]() 
            {
                SceneManager& sm = GameManager::GetInstance()->GetSceneManager();

                Scene* targetScene = nullptr;

                // Only allow switch to Biome1 from lobby
                if (sceneType == static_cast<Bousk::uint8>(NetMsg::Biome1))
                    targetScene = sm.GetScene<Biome1>();
                else
                    return;

                // déplacer tous les joueurs
                for (auto& kv : m_players)
                {
                    Entity* pawnEnt = kv.second->pawn->GetEntity();
                    if (!pawnEnt) continue;

                    pawnEnt->m_transform.SetPosition(0.0f, 2.0f, 0.0f);

                    Scene* prev = sm.GetSceneOfEntity(pawnEnt);
                    if (prev && prev != targetScene)
                    {
                        // Transfer pawn and all children recursively so colliders follow the pawn
                        TransferEntityRecursive(prev, targetScene, pawnEnt);
                    }
                }

                // enregistrer dans Biome1 uniquement
                if (sceneType == static_cast<Bousk::uint8>(NetMsg::Biome1))
                {
                    if (auto* biome1 = sm.GetScene<Biome1>())
                    {
                        for (auto& kv : m_players)
                            biome1->AddPlayerReference(kv.second);
                    }
                }

                // clear lobby data
                m_players.clear();
                m_lastInputTime.clear();

                // switch scene => Biome1
                sm.SetSceneActive<Biome1>(true);
                sm.SetSceneActive<Lobby>(false);
            });

        return;
    }
}

void Lobby::NetworkSendPacket(UDPSocket* socket)
{

}
