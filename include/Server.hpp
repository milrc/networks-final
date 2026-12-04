// Heavily referenced from http://2652589.xyz/enet_documentation/
// A simple echo server for telling all peers about new players
#pragma once

#include <enet/enet.h>

class Server {
    ENetHost* server;
    ENetAddress address;

    ENetHost* createServer();
    bool init();

public:
    Server();
    void Process();
    ~Server();
};
