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
    std::unordered_map<unsigned int, ENetPeer*> IDToPeer;
    std::unordered_map<ENetPeer*, unsigned int> PeerToID;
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

    // Delete copy constructor and assignment operator to prevent duplication
    Peer(const Peer&) = delete;
    Peer& operator=(const Peer&) = delete;
    
    // Delete move constructor and move assignment operator
    Peer(Peer&&) = delete;
    Peer& operator=(Peer&&) = delete;

    static Peer& GetInstance();

    void Init();
    void Process();
    bool Poll(Packet& packet);
    void Send(unsigned int id, Packet p, bool reliable = false);
    void SendToAll(Packet p, bool reliable = false);
    ~Peer();
};
