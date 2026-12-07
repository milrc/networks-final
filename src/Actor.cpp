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
}

void Actor::Draw() {
    Camera& camera = Camera::GetInstance();
    Vector2 dest = Vector2::Lerp(Character.GetPosition(), Vector2(camera.worldToScreenX(Body->Position.x), camera.worldToScreenY(Body->Position.y)), 1.0);
    Character.Move(dest.x, dest.y);
    Character.Draw();
}

Actor::~Actor() {
    delete Body;
}
