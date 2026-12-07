#pragma once
#include "ChatLog.hpp"
#include "Math.hpp"
#include "RigidBody.hpp"
#include "Sprite.hpp"
#include "TextInput.hpp"
#include "ChatLog.hpp"
#include "Peer.hpp"
#include <SDL2/SDL.h>
#include <string>

class Player {
public:
    bool AcceptingTextInput = false;
    bool MoveLeft = false;
    bool MoveRight = false;
    bool MoveUp = false;
    bool MoveDown = false;
    RigidBody* Body = nullptr;
    TextInput* textInput = nullptr;
    ChatLog* Chat = nullptr;
    Sprite Character;

    constexpr static const float MAX_SPEED = 250.0;
    constexpr static const float ACCELERATION = 1200.0;
    
    Player(std::string filename, SDL_Renderer* renderer, Peer* _peer);
    void Input(SDL_Event event);
    void Update(float delta);
    void Draw();
    ~Player();

private:
    Peer* peer;
    Vector2 MovementDirection();
    void Move(float delta);
};