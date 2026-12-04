// Heavily referenced from http://2652589.xyz/enet_documentation/
#pragma once

#include <enet/enet.h>
#include <unordered_map>
#include <chrono>

#include "Packet.hpp"

class Server {
    static constexpr int CLIENT_DEAD_TIME = 2;
    ENetHost* server;
    ENetAddress address;
    std::unordered_map<unsigned int, std::chrono::time_point<std::chrono::steady_clock>> clientWatchDogs;
    
    ENetHost* createServer();
    bool init();

public:
    Server();
    bool Poll(Packet& packet);
    void SendToAll(Packet& packet, bool _reliable = false);
    void KickAbsentClients();
    ~Server();
};
