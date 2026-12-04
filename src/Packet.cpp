#include <string>
#include <format>

#include "Packet.hpp"

void Packet::DecodeMessage(std::string message) {
    char prefix = message[0];
    type = (TYPE)(prefix - '0');
    from = std::stoi(message.substr(1, 4), nullptr, 16); //get id from hex string
    if (message.length() > 5) {
        payload = message.substr(5);
    } else {
        payload = "";
    }
}
std::string Packet::EncodeMessage() {
    return std::to_string((int)type) + std::format("{:04x}", from) + payload;
}
Packet::Packet() {}
Packet::Packet(enum TYPE _type, unsigned int _from, std::string _payload) : type(_type), from(_from), payload(_payload) {}
Packet::Packet(std::string message) {
    DecodeMessage(message);
}
