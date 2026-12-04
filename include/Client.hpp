// Heavily referenced from http://2652589.xyz/enet_documentation/
#pragma once

#include <enet/enet.h>

#include "Packet.hpp"

class Client {
    ENetPeer* peer; //server

    ENetAddress address;
    ENetHost* client;
    
    ENetHost* createClient();
    ENetPeer* createPeer();
    bool initENet();

public:
    Client();
    bool Init();
    bool Poll(Packet& packet);
    void Send(Packet& packet);
    ~Client();
};
