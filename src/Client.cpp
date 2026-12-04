// Heavily referenced from http://2652589.xyz/enet_documentation/

#include <enet/enet.h>
#include <iostream>
#include <string>

#include "Client.hpp"
#include "Packet.hpp"

ENetHost* Client::createClient() {
    ENetHost* c = enet_host_create(nullptr, // create a client host
        32,   // one slot for the server plus one for every other peer
        2,    // allow up 2 channels to be used, 0 and 1
        0,    // assume any amount of incoming bandwidth
        0);   // assume any amount of outgoing bandwidth

    if (c == nullptr) {
        std::cerr << "Failed to create client.\n";
    }
    return c;
}

ENetPeer* Client::connectToServer(unsigned int id) {
    // send id with connect request
    ENetPeer* p = enet_host_connect(client, &address, 2, id);
    if (p == nullptr) {
        std::cerr << "No available peers for initiating an ENet connection.\n";
    }
    return p;
}

bool Client::init() {
    if (enet_initialize() != 0) {
        std::cerr << "Failed to initialize ENet.\n";
        return false;
    }
    return true;
}

Client::Client(unsigned int id) {
    init();
    enet_address_set_host(&address, "127.0.0.1");
    address.port = 41416;

    client = createClient();
    server = connectToServer(id);
}
bool Client::Connect() {
    ENetEvent event;
    if (enet_host_service(client, &event, 0) > 0 && event.type == ENET_EVENT_TYPE_CONNECT) {
        return true;
    }
    return false;
}
bool Client::FetchEvent(ENetEvent& event) {
    return enet_host_service(client, &event, 0) > 0;
}
ENetPeer* Client::ConnectTo(const ENetAddress& peerAddress, unsigned int id) {
    ENetPeer* p = enet_host_connect(client, &peerAddress, 2, id);
    if (p == nullptr) {
        std::cerr << "No free slot to connect to peer.\n";
    }
    return p;
}
void Client::Send(ENetPeer* peer, Packet& packet, bool _reliable) {
    std::string encoded = packet.EncodeMessage();
    ENetPacket* ePacket = enet_packet_create(encoded.c_str(), encoded.length() + 1, _reliable ? ENET_PACKET_FLAG_RELIABLE : ENET_PACKET_FLAG_UNRELIABLE_FRAGMENT);
    enet_peer_send(peer, 0, ePacket);
}
Client::~Client() {
    enet_peer_disconnect(server, 0);
    enet_host_flush(client);
    enet_host_destroy(client);
    enet_deinitialize();
}
