#pragma once

#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "TextRenderer.hpp"

class TextInput {
    TextRenderer* textRenderer = nullptr;
    SDL_Renderer* renderer;
    std::string text;

public:
    Point Position = {0, 0};

    TextInput(SDL_Renderer* _renderer) {
        renderer = _renderer;
        textRenderer = new TextRenderer(renderer);
    }
    void Draw() {
        textRenderer->Position = Position;
        textRenderer->Draw();
    }
    std::string GetText() {
        return text;
    }
    void SetText(std::string Text) {
        text = Text;
        if (!text.empty())
            textRenderer->SetText(text);
    }
    void ClearText() {
        textRenderer->Clear();
    }
    void Input(SDL_Event event) {
        SDL_Keycode key = event.key.keysym.sym;
        if (event.type == SDL_KEYDOWN) {
            if (key == SDLK_BACKSPACE) {
                if (!text.empty())
                    text = text.substr(0, text.length() - 1);
            } else if (key == SDLK_SPACE) {
                text += " ";
            } else if (key >= 32 && key <= 126) {
                text += SDL_GetKeyName(event.key.keysym.sym);
            }
            if (!text.empty())
                textRenderer->SetText(text);
        }
    }
    ~TextInput() {
        delete textRenderer;
    }
};