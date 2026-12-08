#include <string>
#include <format>

#include "Packet.hpp"

void Packet::DecodeMessage(std::string message) {
    char prefix = message[0];
    type = (TYPE)(prefix - '0');
    from = std::stoi(message.substr(1, 4), nullptr, 16); //get id from hex string
    about = std::stoi(message.substr(5, 4), nullptr, 16);
    if (message.length() > 9) {
        payload = message.substr(9);
    } else {
        payload = "";
    }
}
std::string Packet::EncodeMessage() {
    return std::to_string((int)type) + std::format("{:04x}", from) + std::format("{:04x}", about) + payload;
}
Packet::Packet() {}
Packet::Packet(enum TYPE _type, unsigned int _about, std::string _payload) : type(_type), about(_about), payload(_payload) {}
Packet::Packet(std::string message) {
    DecodeMessage(message);
}
