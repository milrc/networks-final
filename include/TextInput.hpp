#pragma once

#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "SDL_events.h"
#include "TextRenderer.hpp"

class TextInput {
    TextRenderer* textRenderer = nullptr;
    SDL_Renderer* renderer;
    std::string text;

public:
    Point Position = {0, 0};

    TextInput(SDL_Renderer* _renderer);
    void Draw();
    std::string GetText();
    void SetText(std::string Text);
    void ClearText();
    void Input(SDL_Event event);
    ~TextInput();
};