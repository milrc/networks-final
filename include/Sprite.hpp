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
    void SetTexture(std::string filename);
    void Draw();
    void Move(Point position);
    Vector2 Size();
};
