#include "Character.hpp"

#include <algorithm>
#include <format>

#include "Global.h"
#include "Camera.hpp"
#include "Math.hpp"
#include "Physics.hpp"
#include "Player.hpp"

Character::Character(SDL_Renderer* renderer, int seed) 
    : Head(renderer, "characters/heads/head_"+std::format("{:02}", seed % NUM_HEADS)+".bmp"),
    Body(renderer, "characters/bodies/body_"+std::format("{:02}", seed % NUM_BODIES)+".bmp")
{
    if (seed % (NUM_HATS + 1) == 0) { //one in NUM_HATS chance of no hat
        Hat = nullptr;
    } else {
        Hat = new Sprite(renderer, "characters/hats/hat_"+std::format("{:02}", seed % NUM_HATS)+".bmp");
    }
}

void Character::Draw() {
    Point position = Camera::GetInstance().WorldToScreenPoint(Following->Position);
    float time = (float)Physics::GetInstance().frame*(3.1456/60.0);
    Vector2 bobDirection = Vector2(0, -8.0);
    float rotation = sin(time*5.0)*0.1f;
    bobDirection = bobDirection.Rotate(rotation);
    bobDirection *= abs(sin(time*5.0));
    float mag = std::clamp(Following->Velocity.Magnitude()/Player::MAX_SPEED, 0.0f, 1.0f);
    bobDirection*= mag;
    rotation *= mag;
    position += bobDirection;
    Move(position);
    bool flipped;
    if (Following->Velocity.DistanceTo({0, 0}) < 0.125) { //if stopped
        flipped = movingLeft;
    } else {
        flipped = Following->Velocity.Dot(Vector2(1, 0)) < 0;
        movingLeft = flipped;
    }
    
    Body.Draw({8*PIXEL_SCALING, 16*PIXEL_SCALING}, rotation*90.0, flipped);
    Head.Draw({8*PIXEL_SCALING, 32*PIXEL_SCALING}, rotation*90.0, flipped);
    if (Hat != nullptr)
        Hat->Draw({8*PIXEL_SCALING, 32*PIXEL_SCALING}, rotation*90.0, false);
}

void Character::Move(Point position) {
    Body.Move(position);
    Head.Move(position + Point(0, -16*PIXEL_SCALING));
    if (Hat != nullptr) {
        if (Offering) {
            Hat->Move(position + Point(12, -4)*PIXEL_SCALING);
        } else {
            Hat->Move(position + Point(0, -16)*PIXEL_SCALING);
        }
    }
}

void Character::OfferHat() {
    Offering = true;
}
void Character::CapHat() {
    Offering = false;
}

Character::~Character() {
    if (Hat != nullptr)
        delete Hat;
}