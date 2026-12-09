#pragma once

#include "RigidBody.hpp"
#include "Sprite.hpp"
#include "Math.hpp"

#define NUM_HEADS 12
#define NUM_BODIES 26
#define NUM_HATS 2

class Character {
    bool movingLeft = false;
public:
    RigidBody* Following;
    bool Offering = false;
    Sprite Body;
    Sprite Head;
    Sprite* Hat;
    Character(SDL_Renderer* renderer, int seed);

    void Move(Point position);
    void Draw();
    void OfferHat();
    void CapHat();
    ~Character();
};