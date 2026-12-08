#pragma once

#include <string>

struct Packet {
    enum TYPE {PEER_JOIN, PEER_LEFT, MESSAGE, TRANSFORM_UPDATE, STATUS_CHANGE, FORCE_APPLIED, GIFT_ACCEPT} type;
    unsigned int about;
    std::string payload;
    unsigned int from = 0xFFFF;
    
    Packet();
    Packet(enum TYPE _type, unsigned int _about, std::string _payload);
    Packet(std::string message);
    void DecodeMessage(std::string message);
    std::string EncodeMessage();
};