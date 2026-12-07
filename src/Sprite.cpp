#include <SDL2/SDL.h>
#include <string>
#include "Sprite.hpp"
#include "MediaManager.hpp"
#include "Global.h"
#include "Math.hpp"

Sprite::Sprite(SDL_Renderer* _renderer, std::string name) {
    renderer = _renderer;
    texture = MediaManager::GetInstance().Read(renderer, name.c_str(), src.w, src.h);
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
    position = position.SnapToInterval(GRID_SIZE);
    dst.x = position.x;
    dst.y = position.y;
    SDL_RenderCopy(renderer, texture, &src, &dst);
}

void Sprite::Move(int x, int y) {
    dst.x = x;
    dst.y = y;
}

Vector2 Sprite::Size() {
    return Vector2(src.w, src.h);
}
