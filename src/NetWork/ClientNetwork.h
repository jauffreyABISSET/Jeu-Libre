#pragma once

#include "NetWork/EnumNetProtocol.h"
#include "Engine/AppManager.h"

class AppClient; // forward

inline void SendNetMsg_Safe(NetMsg type1, NetMsg type2, const std::string& payload, uint32_t id = 0)
{
    AppManager* app = AppManager::GetApp();
    if (!app) return;

    AppClient* client = app->GetAppInstance<AppClient>();
    if (client)
        client->SendNetMsg(type1, type2, payload, id);
}

inline void SendNetMsg_Safe(NetMsg type, const std::string& payload, uint32_t id = 0)
{
    AppManager* app = AppManager::GetApp();
    if (!app) return;

    AppClient* client = app->GetAppInstance<AppClient>();
    if (client)
        client->SendNetMsg(type, payload, id);
}
