#pragma once

#include <string>

struct Packet {
    enum TYPE {PEER_JOIN, PEER_LEFT, MESSAGE, TRANSFORM_UPDATE} type;
    unsigned int from;
    std::string payload;
    
    void DecodeMessage(std::string message);
    std::string EncodeMessage();
};