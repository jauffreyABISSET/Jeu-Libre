#pragma once

enum class NetMsg : uint8_t
{
    Unknown = 0,

    Input = 1,

    Snapshot = 2,
    Projectile = 3,
    Destroy = 4,

    Register = 7,
    Login = 8,
    Logout = 9,
	StatsUpdate = 10,

    StartRun = 50,
    SwitchScene = 25,
    SwitchRoom = 26,
	GenerationMap = 27,

    Lobby = 100,
    Biome1 = 101,
    Biome2 = 102,
    Biome3 = 103,

	PNJ = 150,

	Enemy = 200,
	Item = 201,

    DestroyEntity = 202,

    RoomEvent = 210,
};

enum class ItemType : uint8_t
{
    NONE = 0,

    WeaponType,

    Bow,
    Sword,
    Grimoire,
    Hammer,
    Staff,

	Chest,
	Potion,
};

enum class PNJType : uint8_t
{
    NONE = 0,

    Merchant,
    QuestGiver,
    HEALER,
};;

enum class PlayerState : uint8_t
{
    Idle = 0,
    GoForward = 1,
    GoBackward = 2,
    GoLeft = 3,
    GoRight = 4,
    Sprint = 5,
    Jump = 6,
    Dash = 7,
	AttackBasic = 8,
	AttackSpecial1 = 9,
	AttackSpecial2 = 10,
	AttackSpecial3 = 11,

    Alive = 12,

	Hiden = 13,
};

//enum class CameraState : uint8_t
//{
//    Idle = 0,
//    RotatingLeft,
//    RotatingRight,
//    ZoomIn,
//    ZoomOut,
//    LookingBack
//};

struct RoomNetData
{
    XMFLOAT3 pos;
    bool doorOpened[4];
    uint8_t doorEventMsg[4];
};

enum class RoomEventType : uint8_t
{
    Cleared = 0,
    TeleportRequest = 1,
    TeleportConfirm = 2
};