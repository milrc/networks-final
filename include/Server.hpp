// Heavily referenced from http://2652589.xyz/enet_documentation/
#pragma once

#include <enet/enet.h>

#include "Packet.hpp"

class Server {
    ENetHost* server;
    ENetAddress address;
    
    ENetHost* createServer();
    bool init();

public:
    Server();
    bool Poll(Packet& packet);
    void SendToAll(Packet& packet, bool _reliable = false);
    ~Server();
};
