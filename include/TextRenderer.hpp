#pragma once

#include "Global.h"
#include "math.hpp"
#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#define FONT "./resources/fonts/Comico-Regular.ttf"
#define FONT_SIZE 16

class TextRenderer {
    bool cleared = false;

public:
    bool Centered = true;
    Point Position = {0, 0};
    SDL_Renderer* renderer;
    TextRenderer(SDL_Renderer* _renderer) {
        renderer = _renderer;
        if (font == nullptr) {
            font = TTF_OpenFont(FONT, FONT_SIZE);
        }
    }
    TextRenderer(SDL_Renderer* _renderer, std::string text) {
        renderer = _renderer;
        if (font == nullptr) {
            font = TTF_OpenFont(FONT, FONT_SIZE);
        }
        SetText(text);
    }
    void SetText(std::string text) {
        cleared = false;
        textSurface = TTF_RenderText_Solid(font, text.c_str(), {WHITE});
        textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    }
    void Clear() {
        cleared = true;
    }
    void Draw() {
        if (cleared) return;
        if (textSurface == nullptr || textTexture == nullptr) SetText(" ");
        // rectangle where the text is drawn 
        SDL_Rect textRect = {Position.x - textSurface->w/2, Position.y - textSurface->h/2, textSurface->w, textSurface->h}; 
        SDL_RenderCopy(renderer, textTexture, NULL, &textRect);
    }

private:
    inline static TTF_Font *font = nullptr;
    SDL_Surface *textSurface = nullptr;
    SDL_Texture *textTexture = nullptr;
};