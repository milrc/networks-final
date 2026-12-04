// Heavily referenced from http://2652589.xyz/enet_documentation/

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
bool Server::Poll(Packet& packet) {
    ENetEvent event;
    if (enet_host_service(server, &event, 0) > 0) {
        switch (event.type) {
            case ENET_EVENT_TYPE_RECEIVE: {
                std::string message(reinterpret_cast<char*>(event.packet->data), event.packet->dataLength);
                packet.DecodeMessage(message);
                SendToAll(packet);

                //reset watchdog for this peer
                clientWatchDogs[packet.from] = std::chrono::steady_clock::now();
                return true; // we received something this poll
            }
            //forget enet's connect/disconnect so we can tie them to ids.
            case ENET_EVENT_TYPE_CONNECT:
            case ENET_EVENT_TYPE_DISCONNECT:
            case ENET_EVENT_TYPE_NONE:
                return false;
        }
    }
    return false; // nothing left to read
}
void Server::SendToAll(Packet& packet, bool _reliable) {
    std::string encoded = packet.EncodeMessage();
    ENetPacket* ePacket = enet_packet_create(encoded.c_str(), encoded.length() + 1, _reliable ? ENET_PACKET_FLAG_RELIABLE : ENET_PACKET_FLAG_UNRELIABLE_FRAGMENT);
    enet_host_broadcast(server, 0, ePacket);
}
void Server::KickAbsentClients() {
    for (const auto& [id, lastMessage] : clientWatchDogs) {
        if (lastMessage + std::chrono::seconds(Server::CLIENT_DEAD_TIME) <= std::chrono::steady_clock::now() ) {
            Packet kick = {Packet::TYPE::PEER_LEFT, id, std::to_string(id)};
            SendToAll(kick);
            clientWatchDogs.erase(id);
        }
    }
}
Server::~Server() {
    enet_host_destroy(server);
    enet_deinitialize();
}
