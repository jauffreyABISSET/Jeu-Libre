#include "pch.h"
#include "EnemyFactory.h"
#include <iostream>
#include "AppServer.h"

Entity* EnemyFactory::SpawnCapybara(Scene* scene, const XMFLOAT3& pos)
{
    if (!scene) return nullptr;

    Entity* enemy = scene->CreateOBJ("Capybara", "Capybara");

    enemy->SetName("Capybara");
    enemy->m_transform.SetPosition(pos);

    bool colliderAddedOnChild = false;
    for (Entity* child : enemy->GetChildren()) {
        if (!child) continue;
        if (child->GetComponent<ComponentMeshRenderer>()) {
            if (!child->GetComponent<ComponentBoxCollider>()) child->AddComponent<ComponentBoxCollider>();
            if (!child->GetComponent<ComponentCollider>()) child->AddComponent<ComponentCollider>();

            child->InitComponents();
            colliderAddedOnChild = true;
            break;
        }
    }

    if (!colliderAddedOnChild) {
        if (!enemy->GetComponent<ComponentBoxCollider>()) enemy->AddComponent<ComponentBoxCollider>();
        if (!enemy->GetComponent<ComponentCollider>()) enemy->AddComponent<ComponentCollider>();
        enemy->InitComponents();
    }

    enemy->AddComponent<ComponentGravity>();
    enemy->AddScript<CapybaraEnemyScript>();
    enemy->AddScript<ScriptShoot>();
    enemy->AddScript<ScriptStats>()->SetClass(EnemyType::CAPYBARA);

    for (Entity* child : enemy->GetChildren()) {
        if (!child) continue;
        child->InitComponents();
    }

    enemy->InitComponents();

    bool hasBox = (enemy->GetComponent<ComponentBoxCollider>() != nullptr);
    bool hasCol = (enemy->GetComponent<ComponentCollider>() != nullptr);
    bool hasStats = (enemy->HasScript<ScriptStats>() && enemy->GetScript<ScriptStats>() != nullptr);
    std::cerr << "[EnemyFactory] Spawned " << enemy->GetName()
              << " id=" << enemy->GetID()
              << " scenePtr=" << static_cast<const void*>(enemy->GetScene())
              << " parentHasBox=" << hasBox << " parentHasCollider=" << hasCol << " parentHasStats=" << hasStats
              << " childCount=" << enemy->GetChildren().size() << "\n";

    for (Entity* child : enemy->GetChildren()) {
        if (!child) continue;
        bool c_hasBox = (child->GetComponent<ComponentBoxCollider>() != nullptr);
        bool c_hasCol = (child->GetComponent<ComponentCollider>() != nullptr);
        bool c_hasMesh = (child->GetComponent<ComponentMeshRenderer>() != nullptr);
        std::cerr << "[EnemyFactory]   Child id=" << child->GetID()
                  << " name=\"" << child->GetName() << "\" mesh=" << c_hasMesh
                  << " box=" << c_hasBox << " collider=" << c_hasCol << "\n";
    }

    return enemy;
}

Entity* EnemyFactory::SpawnEnemyShooter(Scene* scene, const XMFLOAT3& pos)
{
    Entity* enemy = scene->CreateEntity();

    enemy->SetName("ShooterEnemy");

    enemy->m_transform.SetPosition(pos);
    enemy->m_transform.SetScale(4.f, 4.f, 4.f);

    enemy->AddComponent<ComponentBoxCollider>();
    enemy->AddComponent<ComponentCollider>();

    enemy->AddScript<ScriptShoot>();
    enemy->AddComponent<ComponentGravity>();

    auto mesh = enemy->AddComponent<ComponentMeshRenderer>();
    mesh->SetGeometry(GeometryFactory::CreateCube());
    if (mesh->GetMaterial())
        mesh->GetMaterial()->SetColor(ShooterEnemyConfig().baseColor);
    mesh->SetVisible(true);

    enemy->AddScript<ShooterEnemyScript>();

    std::cerr << "[EnemyFactory] Spawned " << enemy->GetName()
              << " id=" << enemy->GetID()
              << " scenePtr=" << static_cast<const void*>(enemy->GetScene()) << "\n";

    return enemy;
}

Entity* EnemyFactory::SpawnEnemyRailForward(Scene* scene, const XMFLOAT3& pos)
{
    Entity* enemy = scene->CreateEntity();

    enemy->SetName("RailEnemyForward");

    enemy->m_transform.SetPosition(pos);
    enemy->m_transform.SetScale(4.f, 4.f, 4.f);

    // Ajout du collider (serveur)
    enemy->AddComponent<ComponentBoxCollider>();
    enemy->AddComponent<ComponentCollider>();

    enemy->AddScript<ScriptShoot>();
    enemy->AddComponent<ComponentGravity>();

    auto mesh = enemy->AddComponent<ComponentMeshRenderer>();
    mesh->SetGeometry(GeometryFactory::CreateCylinder());
    if (mesh->GetMaterial())
        mesh->GetMaterial()->SetColor(RailEnemyConfig().baseColor);
    mesh->SetVisible(true);

    enemy->AddScript<RailEnemyForwardScript>();

    std::cerr << "[EnemyFactory] Spawned " << enemy->GetName()
              << " id=" << enemy->GetID()
              << " scenePtr=" << static_cast<const void*>(enemy->GetScene()) << "\n";

    return enemy;
}

Entity* EnemyFactory::SpawnEnemyRailBackward(Scene* scene, const XMFLOAT3& pos)
{
    Entity* enemy = scene->CreateEntity();

    enemy->SetName("RailEnemyBackward");

    enemy->m_transform.SetPosition(pos);
    enemy->m_transform.SetScale(4.f, 4.f, 4.f);
    enemy->AddComponent<ComponentBoxCollider>();
    enemy->AddComponent<ComponentCollider>();

    enemy->AddScript<ScriptShoot>();
    enemy->AddComponent<ComponentGravity>();

    auto mesh = enemy->AddComponent<ComponentMeshRenderer>();
    mesh->SetGeometry(GeometryFactory::CreateCylinder());
    if (mesh->GetMaterial())
        mesh->GetMaterial()->SetColor(RailEnemyConfig().baseColor);
    mesh->SetVisible(true);

    enemy->AddScript<RailEnemyBackwardScript>();

    std::cerr << "[EnemyFactory] Spawned " << enemy->GetName()
              << " id=" << enemy->GetID()
              << " scenePtr=" << static_cast<const void*>(enemy->GetScene()) << "\n";

    return enemy;
}