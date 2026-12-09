#include "TextRenderer.hpp"

#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "Global.h"
#include "math.hpp"

TextRenderer::TextRenderer(SDL_Renderer* _renderer) {
    renderer = _renderer;
    if (font == nullptr) {
        font = TTF_OpenFont(FONT, FONT_SIZE);
    }
}
TextRenderer::TextRenderer(SDL_Renderer* _renderer, std::string text) {
    renderer = _renderer;
    if (font == nullptr) {
        font = TTF_OpenFont(FONT, FONT_SIZE);
    }
    SetText(text);
}
void TextRenderer::SetText(std::string text) {
    cleared = false;
    textSurface = TTF_RenderText_Solid(font, text.c_str(), {BLACK});
    textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
}
void TextRenderer::Clear() {
    cleared = true;
}
void TextRenderer::Draw() {
    if (cleared) return;
    if (textSurface == nullptr || textTexture == nullptr) SetText(" ");
    // rectangle where the text is drawn 
    SDL_Rect textRect = {Position.x - textSurface->w/2, Position.y - textSurface->h/2, textSurface->w, textSurface->h}; 
    SDL_RenderCopy(renderer, textTexture, NULL, &textRect);
}
