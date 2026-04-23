#pragma once

struct ServerPlayer
{
    uint32_t id = 0;
    std::unique_ptr<Player> pawn;
    std::vector<PlayerState> lastInput = {};

    std::string ip;
    u_short port = 0;

    bool logged = false;
};