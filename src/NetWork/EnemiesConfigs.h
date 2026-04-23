#pragma once

struct EnemyConfig
{
    float speed = 0.f;
    float followDistance = 0.f;
    float attackDistance = 0.f;
    float attackCooldown = 0.f;

    int pointsGiven = 0;

    XMFLOAT4 baseColor = Color::White;
};

struct GhostEnemyConfig : EnemyConfig
{
    GhostEnemyConfig()
    {
        speed = 5.f;
        followDistance = 500.f;
        attackDistance = 2.f;
        attackCooldown = 4.5f;

        pointsGiven = 100;

        baseColor = Color::DarkGreen;
    }
};

struct ShooterEnemyConfig : EnemyConfig
{
    ShooterEnemyConfig()
    {
        speed = 4.f;
        followDistance = 600.f;
        attackDistance = 60.f;
        attackCooldown = 2.5f;

        pointsGiven = 200;

        baseColor = Color::Red;
    }
};

struct RailEnemyConfig : EnemyConfig
{
    RailEnemyConfig()
    {
        speed = 6.f;
        followDistance = -1.f;
        attackDistance = 12.f;
        attackCooldown = 1.8f;

        pointsGiven = 150;

        baseColor = Color::BlueViolet;
    }
};