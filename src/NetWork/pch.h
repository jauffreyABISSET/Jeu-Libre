#pragma once

#include "FrameWork.h"

#define BUFFER_SIZE 1024

#define SNAPTHRESHOLDPOSITION 10
#define SNAPTHRESHOLDROTATION 100

#define PORT_SERVER 1888

#define SERVER_TICK_RATE 60.f
#define SERVER_TICK_RATE_MS (1000.f / SERVER_TICK_RATE)
#define CLIENT_TICK_RATE 60.f
#define CLIENT_TICK_RATE_MS (1000.f / CLIENT_TICK_RATE)

#define MOUSE_SENSITIVITY 0.005f

#include "EnumNetProtocol.h"

#include "PlayerClassEnum.h"
#include "EnemyClassEnum.h"
#include "LoadOBJ.h"

#include "ScriptPlayer.h"
#include "ScriptStats.h"
#include "ScriptRoomEvent.h"
#include "Stats.h"
#include "ScriptWeapon.h"
#include "ScriptTeleport.h"
#include "BulletEnum.h"
#include "EnumWeapon.h"
#include "EnemiesConfigs.h"

inline float GetWindowWidth() { return GameManager::GetInstance()->GetWindow()->GetClientWidth(); }
inline float GetWindowHeight() { return GameManager::GetInstance()->GetWindow()->GetClientHeight(); }
inline float GetCenterWindowX() { return GameManager::GetInstance()->GetWindow()->GetClientWidth() * 0.5f; }
inline float GetCenterWindowY() { return GameManager::GetInstance()->GetWindow()->GetClientHeight() * 0.5f; }