//Non blocking start up
//- Add an 'update' method for working on tasks
//- Move 'create a client' to a task that is worked on intermittenly.

#include <chrono>
#include <queue>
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
    client = new Client();
    connectionGiveUpTime = std::chrono::steady_clock::now()+std::chrono::seconds(2); //try to create a client
}
bool Peer::Poll(Packet& packet) {
    if (State == HOSTING_SERVER) {
        return server->Poll(packet);
    } else if (State == CONNECTED_TO_SERVER) {
        return client->Poll(packet);
    }
    //not connected
    return false;
}
void Peer::Process() {
    if (State == LOOKING_FOR_CONNECTION) {
        if (std::chrono::steady_clock::now() < connectionGiveUpTime) {
            //try to connect
            if (client->Connect()) {
                std::cout << "Connected to server.\n";
                //We are a client
                State = CONNECTED_TO_SERVER;
                //broadcast who we are
                Send({Packet::TYPE::PEER_JOIN, ID, std::to_string(ID)});
            }
        } else { //attempts timed out
            enet_peer_reset(client->peer);
            std::cout << "Failed to find server..\n";
            //create out own server
            delete client;
            client = nullptr;
            //Create server
            server = new Server();
            State = HOSTING_SERVER;
        }
    } else if (State == HOSTING_SERVER) {
        server->KickAbsentClients();
    }
}
void Peer::Send(Packet p) {
    if (State == HOSTING_SERVER) {
        server->SendToAll(p);
    } else if (State == CONNECTED_TO_SERVER) {
        client->Send(p);
    }
}
Peer::~Peer() {
    if (client != nullptr)
        delete client;
    if (server != nullptr)
        delete server;
}
