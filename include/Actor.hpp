#pragma once

#include "Character.hpp"
#include "Node.hpp"

#include <SDL2/SDL.h>
#include <string>

#include "RigidBody.hpp"
#include "Character.hpp"
#include "ChatLog.hpp"
#include "Player.hpp"

class Actor : public Node {
public:
    Node* Parent = nullptr;
    RigidBody* Body = nullptr;
    std::string idleTexture = "player.bmp";
    std::string giftingTexture = "crown.bmp";
    Character Character;
    ChatLog* Chat = nullptr;
    bool Gifting = false;
    unsigned int ID;

    // actor handling
    Vector2 lastKnownPos;
    Vector2 lastKnownVelocity;
    float lerpValue;

    Actor(unsigned int id, SDL_Renderer* renderer);
    void Update(float delta);
    void Draw();
    void UpdateGiftSprite(bool gifting);
    void ParseStatus(std::string payload);
    void ParseTransform(std::string payload);
    void ImmediateTransform(std::string payload);
    void HandlePlayerTouch(Player* player);
    ~Actor();
};