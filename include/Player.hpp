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
    Buffer Grounded = Buffer(7);
    Buffer Jumping = Buffer(7);
    RigidBody* Body = nullptr;
    Sprite Character;

    constexpr static const float MAX_SPEED = 400.0;
    constexpr static const float ACCELERATION = 1200.0;
    constexpr static const float JUMP_FORCE = 300.0;
    constexpr static const float PUSH_FORCE = 80000.0;
    
private:
    Vector2 MovementDirection();
    void Move(float delta);
    void Jump();

public:
    Player(std::string filename, SDL_Renderer* renderer);
    float getMaxSpeed() const;
    void Input(SDL_Event event);
    void Update(float delta);
    void Draw();
};