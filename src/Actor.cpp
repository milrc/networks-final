#include "ChatLog.hpp"
#include "Math.hpp"
#include "Physics.hpp"
#include "RigidBody.hpp"
#include "Actor.hpp"
#include "Camera.hpp"
#include "Sprite.hpp"
#include "Player.hpp"
#include <SDL2/SDL.h>
#include <string>

Actor::Actor(unsigned long long id, std::string filename, SDL_Renderer* renderer) : Character(renderer, filename) {
    ID = id;
    Body = new RigidBody({0, 400}, Character.Size().x, Character.Size().y, false);
    Body->AffectedByGravity = false;
    Chat = new ChatLog(renderer);
}

void Actor::Draw() {
    Point cameraSpacePosition = Camera::GetInstance().WorldToScreenPoint(Body->Position);
    Character.Move(cameraSpacePosition);
    Character.Draw();

    Chat->Position = cameraSpacePosition + Point(0, -25) + Point(Body->Width/2, Body->Height/2);
    Chat->Update();
    Chat->Draw();
}

Actor::~Actor() {
    delete Body;
    delete Chat;
}
