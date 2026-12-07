#pragma once


#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "Math.hpp"

#define FONT "./resources/fonts/Comico-Regular.ttf"
#define FONT_SIZE 16

class TextRenderer {
    bool cleared = false;

public:
    bool Centered = true;
    Point Position = {0, 0};
    SDL_Renderer* renderer;
    TextRenderer(SDL_Renderer* _renderer);
    TextRenderer(SDL_Renderer* _renderer, std::string text);
    void SetText(std::string text);
    void Clear();
    void Draw();

private:
    inline static TTF_Font *font = nullptr;
    SDL_Surface *textSurface = nullptr;
    SDL_Texture *textTexture = nullptr;
};