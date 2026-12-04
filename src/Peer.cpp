#include <sys/time.h>
#include <iostream>

#include "Peer.hpp"

unsigned int Peer::generateID() {
    //seed the rng with current time;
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
    client = new Client();
    if (client->Init()) {
        //We are a client
        isServer = false;
        //broadcast who we are
        Send({Packet::TYPE::PEER_JOIN, ID, std::to_string(ID)});
    } else {
        delete client;
        client = nullptr;
        //Create server
        server = new Server();
        isServer = true;
    }
}
bool Peer::Poll(Packet& packet) {
    if (isServer) {
        return server->Poll(packet);
    }
    return client->Poll(packet);
}
void Peer::Send(Packet p) {
    if (isServer) {
        server->SendToAll(p);
    } else {
        client->Send(p);
    }
}
Peer::~Peer() {
    if (client != nullptr)
        delete client;
    if (server != nullptr)
        delete server;
}
