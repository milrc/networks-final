#include <chrono>
#include <queue>
#include <string>
#include <sys/time.h>
#include <iostream>

#include "Peer.hpp"

unsigned int Peer::generateID() {
    //seed the rng with current time
    struct timeval start;
    gettimeofday(&start, NULL);
    srand((unsigned int)start.tv_usec);
    srand(rand()); //throw first number to mix seed

    unsigned int random = rand();
    random %= 0xffff;
    return random;
}

Peer::Peer() {
    ID = generateID();
    std::cout << "I am: " << ID << "\n";
    //Try to join server
    std::cout << "Looking for server...\n";
    client = new Client(ID);
    connectionGiveUpTime = std::chrono::steady_clock::now()+std::chrono::seconds(2); //try to create a client
}
bool Peer::Poll(Packet& packet) {
    if (lookingForConnection) return false; //not connected
    if (unresolvedPackets.empty()) {
        return false;
    } else {
        packet = unresolvedPackets.front();
        unresolvedPackets.pop();
        return true;
    }
}
void Peer::Process() {
    if (server != nullptr) //if we own the server:
        server->Process(); //introduce new members to everyone

    if (lookingForConnection) {
        if (client->Connect()) {
            std::cout << "Connected to server.\n";
            lookingForConnection = false;
        } else if (server == nullptr && std::chrono::steady_clock::now() >= connectionGiveUpTime) {
            std::cout << "Failed to find server..\n";
            enet_peer_reset(client->server);
            delete client;
            //create our own server and join it
            server = new Server();
            client = new Client(ID);
        }
        return; //don't fetch events if we are still connecting
    }

    ENetEvent event;
    while (client->FetchEvent(event)) {
        switch (event.type) {
            case ENET_EVENT_TYPE_CONNECT:
                if (event.peer != client->server) {
                    unsigned int id;
                    auto pending = pendingPeers.find(event.peer);
                    if (pending != pendingPeers.end()) {
                        //a connection we started finished
                        id = pending->second;
                        pendingPeers.erase(pending);
                    } else {
                        //someone connected to us
                        id = event.data;
                    }
                    knownPeers[id] = event.peer;
                    unresolvedPackets.push({Packet::PEER_JOIN, id, ""});
                }
                break;
            case ENET_EVENT_TYPE_DISCONNECT:
                if (event.peer == client->server) {
                    std::cout << "Lost connection to server.\n";
                } else {
                    //someone else lost connection
                    pendingPeers.erase(event.peer); //remove if they were pending
                    //find address for that peer if they were known
                    for (auto it = knownPeers.begin(); it != knownPeers.end(); ++it) {
                        if (it->second == event.peer) {
                            unresolvedPackets.push({Packet::PEER_LEFT, it->first, ""});
                            knownPeers.erase(it);
                            break;
                        }
                    }
                }
                break;
            case ENET_EVENT_TYPE_RECEIVE: {
                std::string message(reinterpret_cast<char*>(event.packet->data), event.packet->dataLength);
                enet_packet_destroy(event.packet);
                Packet p(message);
                if (event.peer == client->server) {
                    //messages from the server
                    createNewPeer(p);
                } else {
                    //messages from peers
                    unresolvedPackets.push(p);
                }
                break;
            }
            case ENET_EVENT_TYPE_NONE:
                break;
        }
    }
}
void Peer::createNewPeer(Packet& p) {
    if (p.type != Packet::PEER_JOIN) return;
    if (p.from == ID || knownPeers.contains(p.from)) return; //about our client or already known

    //"host:port"
    size_t colon = p.payload.find(':');
    if (colon == std::string::npos) return;
    ENetAddress address;
    address.host = (enet_uint32)std::stoul(p.payload.substr(0, colon)); //steal unsigned long from payloadd
    address.port = (enet_uint16)std::stoul(p.payload.substr(colon + 1)); //steal port

    ENetPeer* newPeer = client->ConnectTo(address, ID);
    if (newPeer != nullptr)
        pendingPeers[newPeer] = p.from;
}
void Peer::Send(unsigned int id, Packet p, bool reliable) {
    auto it = knownPeers.find(id);
    if (it != knownPeers.end())
        client->Send(it->second, p, reliable);
}
void Peer::SendToAll(Packet p, bool reliable) {
    for (auto [id, peer] : knownPeers) {
        client->Send(peer, p, reliable);
    }
}
Peer::~Peer() {
    if (client != nullptr)
        delete client;
    if (server != nullptr)
        delete server;
}
