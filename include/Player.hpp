#pragma once

#include "Node.hpp"

#include <SDL2/SDL.h>
#include <string>

#include "ChatLog.hpp"
#include "Math.hpp"
#include "RigidBody.hpp"
#include "Sprite.hpp"
#include "TextInput.hpp"
#include "ChatLog.hpp"
#include "Character.hpp"

class Player : public Node {
public:
    bool AcceptingTextInput = false;
    bool Gifting = false;
    bool MoveLeft = false;
    bool MoveRight = false;
    bool MoveUp = false;
    bool MoveDown = false;
    Node* Parent = nullptr;
    RigidBody* Body = nullptr;
    TextInput* textInput = nullptr;
    ChatLog* Chat = nullptr;
    std::string idleTexture = "player.bmp";
    std::string giftingTexture = "crown.bmp";
    Character Character;

    constexpr static const float MAX_SPEED = 250.0;
    constexpr static const float ACCELERATION = 1200.0;
    
    Player(SDL_Renderer* renderer);
    void Input(SDL_Event event);
    void Update(float delta);
    void Draw();
    void UpdateGiftSprite(bool gifting);
    ~Player();

private:
    Vector2 MovementDirection();
    void Move(float delta);
};