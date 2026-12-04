#pragma once

#include <string>

struct Packet {
    enum TYPE {PEER_JOIN, PEER_LEFT, MESSAGE, TRANSFORM_UPDATE} type;
    unsigned int from;
    std::string payload;
    
    Packet();
    Packet(enum TYPE _type, unsigned int _from, std::string _payload);
    Packet(std::string message);
    void DecodeMessage(std::string message);
    std::string EncodeMessage();
};