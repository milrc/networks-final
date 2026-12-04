// Heavily referenced from http://2652589.xyz/enet_documentation/
#pragma once

#include <enet/enet.h>

#include "Packet.hpp"

class Client {
    ENetHost* createClient();
    ENetPeer* createPeer();
    bool init();
    
public:
    ENetPeer* peer;
    ENetAddress address;
    ENetHost* client;

    Client();
    bool Connect();
    bool Poll(Packet& packet);
    void Send(Packet& packet, bool _reliable = false);
    ~Client();
};
