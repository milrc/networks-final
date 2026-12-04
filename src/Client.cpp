// Heavily referenced from http://2652589.xyz/enet_documentation/

#include <enet/enet.h>
#include <iostream>

#include "Client.hpp"

ENetHost* Client::createClient() {
    ENetHost* c = enet_host_create(nullptr, // create a client host 
        1,    // only allow 1 outgoing connection
        2,    // allow up 2 channels to be used, 0 and 1
        0,    // assume any amount of incoming bandwidth
        0);   // assume any amount of outgoing bandwidth

    if (c == nullptr) {
        std::cerr << "Failed to create client.\n";
    }
    return c;
}

ENetPeer* Client::createPeer() {
    ENetPeer* p = enet_host_connect(client, &address, 2, 0);
    if (p == nullptr) {
        std::cerr << "No available peers for initiating an ENet connection.\n";
    }
    return p;
}

bool Client::initENet() {
    if (enet_initialize() != 0) {
        std::cerr << "Failed to initialize ENet.\n";
        return false;
    }
    return true;
}

Client::Client() {}
bool Client::Init() {
    initENet();
    enet_address_set_host(&address, "127.0.0.1");
    address.port = 41416;

    client = createClient();
    peer = createPeer();

    ENetEvent event;
    if (enet_host_service(client, &event, 500) > 0 && event.type == ENET_EVENT_TYPE_CONNECT) {
        std::cout << "Connection to 127.0.0.1:41416 succeeded.\n";
        return true;
    }
    enet_peer_reset(peer);
    std::cout << "Connection to 127.0.0.1:41416 failed.\n";
    return false;
}
bool Client::Poll(Packet& packet) {
    ENetEvent event;
    if (enet_host_service(client, &event, 0) > 0) {
        switch (event.type) {
            case ENET_EVENT_TYPE_RECEIVE: {
                std::string message(reinterpret_cast<char*>(event.packet->data), event.packet->dataLength);
                packet.DecodeMessage(message);
                return true; //we received something to use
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
void Client::Send(Packet& packet) {
    std::string encoded = packet.EncodeMessage();
    ENetPacket* ePacket = enet_packet_create(encoded.c_str(), encoded.length() + 1, ENET_PACKET_FLAG_RELIABLE);
    enet_peer_send(peer, 0, ePacket);
}
Client::~Client() {
    enet_peer_disconnect(peer, 0);
    enet_host_flush(client);
    enet_deinitialize();
}
