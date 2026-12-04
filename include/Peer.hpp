#pragma once

#include <queue>
#include <chrono>

#include "Packet.hpp"
#include "Server.hpp"
#include "Client.hpp"

class Peer{
    std::chrono::time_point<std::chrono::steady_clock> connectionGiveUpTime;
    Client* client = nullptr;
    Server* server = nullptr;
    unsigned int generateID();

public:
    enum PEER_STATE {LOOKING_FOR_CONNECTION, CONNECTED_TO_SERVER, HOSTING_SERVER} State = LOOKING_FOR_CONNECTION;
    unsigned int ID;
    Peer();
    void Process();
    bool Poll(Packet& packet);
    void Send(Packet p);
    ~Peer();
};