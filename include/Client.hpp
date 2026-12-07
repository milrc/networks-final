// Heavily referenced from http://2652589.xyz/enet_documentation/
#pragma once

#include <enet/enet.h>

#include "Packet.hpp"

class Client {
    ENetHost* createClient();
    ENetPeer* connectToServer(unsigned int id);
    bool init();

public:
    ENetPeer* server;
    ENetAddress address;
    ENetHost* client;

    /**
     * @brief Client with a specified ID. Exists on localhost.
     * 
     * Port - 41416
     * 
     * @param id Client identifier
     */
    Client(unsigned int id);
    bool Connect();
    bool FetchEvent(ENetEvent& event);
    ENetPeer* ConnectTo(const ENetAddress& peerAddress, unsigned int id);
    void Send(ENetPeer* peer, Packet& packet, bool _reliable = false);
    ~Client();
};
