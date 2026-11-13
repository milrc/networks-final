#pragma once

#include "RigidBody.hpp"
#include "Sprite.hpp"
#include <cstdint>

class Box {
protected:
    SDL_Renderer* renderer;
    RigidBody* Body = nullptr;
    float width, height;
    uint8_t r, g, b;
public:

    Box(Vector2 position, float width, float height, bool _static, uint8_t _r, uint8_t _g, uint8_t _b, SDL_Renderer* _renderer);
    void Draw();
};
