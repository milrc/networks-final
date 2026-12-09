#include <deque>

#include "ChatLog.hpp"
#include "Physics.hpp"
#include "TextRenderer.hpp"

ChatLog::ChatLog(SDL_Renderer* _renderer) {
    renderer = _renderer;
}
void ChatLog::Add(std::string message) {
    messages.push_front({
        new TextRenderer(renderer, message),
        Physics::GetInstance().frame
    });
}
void ChatLog::Draw() {
    if (messages.empty()) return;
    int i = 0;
    for (Message m : messages) {
        m.textRenderer->Position = Position + Point(0, i++ * -20);
        m.textRenderer->Draw();
    }
}
void ChatLog::Update() {
    while (!messages.empty() && messages.back().birthFrame + TIME_TO_LIVE < Physics::GetInstance().frame) {
        delete (messages.back().textRenderer);
        messages.pop_back();
    }
}
ChatLog::~ChatLog() {
    while (!messages.empty()) {
        delete (messages.front().textRenderer);
        messages.pop_front();
    }
}
