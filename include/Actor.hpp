#pragma once
#include "Math.hpp"
#include "RigidBody.hpp"
#include "Buffer.hpp"
#include "Sprite.hpp"
#include "Camera.hpp"
#include <SDL2/SDL.h>
#include <string>

class Actor {
public:
    RigidBody* Body = nullptr;
    Sprite Character;
    unsigned long long ID;

public:
    Actor(unsigned long long id, std::string filename, SDL_Renderer* renderer);
    void Draw();
    ~Actor();
};