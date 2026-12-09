#include "Sprite.hpp"

#include <SDL2/SDL.h>
#include <string>

#include "MediaManager.hpp"
#include "Global.h"
#include "Math.hpp"

Sprite::Sprite(SDL_Renderer* _renderer, std::string name) {
    renderer = _renderer;
    SetTexture(name);
}

void Sprite::SetTexture(std::string filename) {
    texture = MediaManager::GetInstance().Read(renderer, filename.c_str(), src.w, src.h);
    src.x=0; 
    src.y=0;
    src.w *= PIXEL_SCALING;
    src.h *= PIXEL_SCALING;
    dst.w=src.w;
    dst.h=src.h;
}

Vector2 Sprite::GetPosition() {
    Vector2 pos = Vector2(dst.x, dst.y);
    return pos;
}

void Sprite::Draw() {
    Point position = Point(dst.x, dst.y);
    dst.x = position.x;
    dst.y = position.y;
    SDL_RenderCopy(renderer, texture, &src, &dst);
}

void Sprite::Draw(float degrees, bool flipped) {
    Point position = Point(dst.x, dst.y);
    dst.x = position.x;
    dst.y = position.y;
    SDL_RenderCopyEx(renderer, texture, &src, &dst, degrees, NULL, flipped ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void Sprite::Draw(Point center, float degrees, bool flipped) {
    Point position = Point(dst.x, dst.y);
    dst.x = position.x;
    dst.y = position.y;
    SDL_Point _center = {center.x, center.y};
    SDL_RenderCopyEx(renderer, texture, &src, &dst, degrees, &_center, flipped ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void Sprite::Move(Point position) {
    dst.x = position.x;
    dst.y = position.y;
}

Vector2 Sprite::Size() {
    return Vector2(src.w, src.h);
}
