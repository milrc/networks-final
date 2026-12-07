#pragma once
#include "Math.hpp"
#include "RigidBody.hpp"
#include "Buffer.hpp"
#include "Sprite.hpp"
#include "Camera.hpp"
#include <SDL2/SDL.h>
#include <string>

class Player {
public:
    bool MoveLeft = false;
    bool MoveRight = false;
    bool MoveUp = false;
    bool MoveDown = false;
    RigidBody* Body = nullptr;
    Sprite Character;

    constexpr static const float MAX_SPEED = 250.0;
    constexpr static const float ACCELERATION = 1200.0;
    
private:
    Vector2 MovementDirection();
    void Move(float delta);

public:
    Player(std::string filename, SDL_Renderer* renderer);
    void Input(SDL_Event event);
    void Update(float delta);
    void Draw();
};