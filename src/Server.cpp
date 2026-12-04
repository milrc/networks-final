// Heavily referenced from http://2652589.xyz/enet_documentation/
// A simple echo server for telling all peers about new players

#include <chrono>
#include <iostream>
#include <string>

#include "Server.hpp"
#include "Packet.hpp"

ENetHost* Server::createServer() {
    ENetHost* s = enet_host_create(&address,
        32,   // allow up to 32 clients and/or outgoing connections
        2,    // allow up to 2 channels to be used, 0 and 1
        0,    // assume any amount of incoming bandwidth
        0);   // assume any amount of outgoing bandwidth
    if (s == nullptr) {
        std::cerr << "Failed to create server.\n";
    } else {
        std::cout << "Successfully created server.\n";
    }
    return s;
}

bool Server::init() {
    if (enet_initialize() != 0) {
        std::cerr << "Failed to initialize ENet.\n";
        return false;
    }
    return true;
}

Server::Server() {
    init();
    address.host = ENET_HOST_ANY;
    address.port = 41416;
    server = createServer();
}
void Server::Process() {
    ENetEvent event;
    while (enet_host_service(server, &event, 0) > 0) {
        switch (event.type) {
            case ENET_EVENT_TYPE_CONNECT: {
                // tell everyone about the new peer
                ENetAddress& a = event.peer->address;
                Packet p(Packet::PEER_JOIN, event.data, std::to_string(a.host) + ":" + std::to_string(a.port));
                std::string encoded = p.EncodeMessage();
                ENetPacket* ePacket = enet_packet_create(encoded.c_str(), encoded.length() + 1, ENET_PACKET_FLAG_RELIABLE);
                enet_host_broadcast(server, 0, ePacket);
                break;
            }
            case ENET_EVENT_TYPE_RECEIVE:
                //forget any message to the server
                enet_packet_destroy(event.packet);
                break;
            case ENET_EVENT_TYPE_DISCONNECT:
            case ENET_EVENT_TYPE_NONE:
                break;
        }
    }
}
Server::~Server() {
    enet_host_destroy(server);
    enet_deinitialize();
}
