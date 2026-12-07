#include "TextInput.hpp"

#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "SDL_events.h"
#include "SDL_keycode.h"
#include "TextRenderer.hpp"

TextInput::TextInput(SDL_Renderer* _renderer) {
    renderer = _renderer;
    textRenderer = new TextRenderer(renderer);
}
void TextInput::Draw() {
    textRenderer->Position = Position;
    textRenderer->Draw();
}
std::string TextInput::GetText() {
    return text;
}
void TextInput::SetText(std::string Text) {
    text = Text;
    if (!text.empty())
        textRenderer->SetText(text);
}
void TextInput::ClearText() {
    textRenderer->Clear();
}
void TextInput::Input(SDL_Event event) {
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
TextInput::~TextInput() {
    delete textRenderer;
}
