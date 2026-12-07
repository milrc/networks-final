#pragma once
#include "Physics.hpp"
#include "TextRenderer.hpp"
#include <deque>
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
    ChatLog(SDL_Renderer* _renderer) {
        renderer = _renderer;
    }
    void Add(std::string message) {
        messages.push_front({
            new TextRenderer(renderer, message),
            Physics::GetInstance().frame
        });
    }
    void Draw() {
        if (messages.empty()) return;
        int i = 0;
        for (Message m : messages) {
            m.textRenderer->Position = Position + Point(0, i++ * -20);
            m.textRenderer->Draw();
        }
    }
    void Update() {
        while (!messages.empty() && messages.back().birthFrame + TIME_TO_LIVE < Physics::GetInstance().frame) {
            delete (messages.back().textRenderer);
            messages.pop_back();
        }
    }
    ~ChatLog() {
        while (!messages.empty()) {
            delete (messages.front().textRenderer);
            messages.pop_front();
        }
    }
};
