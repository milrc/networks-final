#pragma once

#include <SDL2/SDL.h>
#include <string>
#include "Math.hpp"

class Sprite{
protected:
    SDL_Texture* texture;
    SDL_Rect src, dst;
    SDL_Renderer* renderer;

public:
    Sprite(SDL_Renderer* _renderer, std::string name);
    Vector2 GetPosition();
    void SetTexture(std::string filename);
    void Draw();
    void Draw(float degrees, bool flipped);
    void Draw(Point center, float degrees, bool flipped);
    void Move(Point position);
    Vector2 Size();
};
