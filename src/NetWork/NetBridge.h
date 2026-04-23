#pragma once

#include "NetWork/EnumNetProtocol.h"
#include <string>
#include <cstdint>

using NetSend2Fn = void(*)(NetMsg, NetMsg, const std::string&, uint32_t);
using NetSend1Fn = void(*)(NetMsg, const std::string&, uint32_t);

// inline variables (C++17) provide a default null callback that can be set by the client
inline NetSend2Fn g_netSend2 = nullptr;
inline NetSend1Fn g_netSend1 = nullptr;

inline void Net_SendMsg(NetMsg type, const std::string& payload, uint32_t id = 0)
{
    if (g_netSend1) g_netSend1(type, payload, id);
}

inline void Net_SendMsg(NetMsg type1, NetMsg type2, const std::string& payload, uint32_t id = 0)
{
    if (g_netSend2) g_netSend2(type1, type2, payload, id);
}
