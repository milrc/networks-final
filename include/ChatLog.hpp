#pragma once

#include <deque>

#include "TextRenderer.hpp"

#define TIME_TO_LIVE (6 * 60)

class ChatLog {
    struct Message {
        TextRenderer* textRenderer = nullptr;
        int birthFrame = 0;
    };
    std::deque<Message> messages;
    SDL_Renderer* renderer;
    
public:
    Point Position;
    ChatLog(SDL_Renderer* _renderer);
    void Add(std::string message);
    void Draw();
    void Update();
    ~ChatLog();
};
