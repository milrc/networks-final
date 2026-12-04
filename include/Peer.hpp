#pragma once

#include "Packet.hpp"
#include "Server.hpp"
#include "Client.hpp"

class Peer{
    bool isServer = false;
    Client* client = nullptr;
    Server* server = nullptr;
    unsigned int generateID();

public:
    unsigned int ID;
    Peer();
    bool Poll(Packet& packet);
    void Send(Packet p);
    ~Peer();
};