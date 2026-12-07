#pragma once

#include <queue>
#include <chrono>
#include <unordered_map>

#include "Packet.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "enet/enet.h"

class Peer{
    std::chrono::time_point<std::chrono::steady_clock> connectionGiveUpTime;
    std::unordered_map<unsigned int, ENetPeer*> knownPeers;
    std::unordered_map<ENetPeer*, unsigned int> pendingPeers;
    std::queue<Packet> unresolvedPackets;
    Client* client = nullptr;
    Server* server = nullptr;
    unsigned int generateID();
    bool lookingForConnection = true;

    void createNewPeer(Packet& p);

public:
    unsigned int ID;
    Peer();

    void Process();
    bool Poll(Packet& packet);
    void Send(unsigned int id, Packet p, bool reliable = false);
    void SendToAll(Packet p, bool reliable = false);
    ~Peer();
};
