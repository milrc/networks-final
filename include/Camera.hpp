/*
Modified from Patrick Murphy's Camera in Steal
https://github.com/pdmurphy2/steal
*/

#pragma once
#include "Global.h"
#include "Math.hpp"
#include "RigidBody.hpp"
#include <cmath>
#include <SDL2/SDL.h>

class Camera {
public:
    Vector2 Position;

    Camera();

    // Delete copy constructor and assignment operator to prevent duplication
    Camera(const Camera&) = delete;
    Camera& operator=(const Camera&) = delete;

    // Delete move constructor and move assignment operator
    Camera(Camera&&) = delete;
    Camera& operator=(Camera&&) = delete;

    static Camera& GetInstance();

    void Follow(RigidBody* target);
    void SnapToTarget(); // Jump straight to the target with no smoothing
    void Update(float dt);

    void SnapToInterval(int interval);

    SDL_Rect WorldToScreenRect(const SDL_Rect& worldRect) const;
    Point WorldToScreenPoint(Vector2 Position) const;

private:
    float halfScreenWidth() const;
    float halfScreenHeight() const;
    void clampToWorldBounds();
    RigidBody* target = nullptr;

    float moveSpeed = 7.0f; // how fast the cameras position should catch up with where it wants to go
    float directionInfluence = 0.0; //how many pixels the camera should look ahead of the player
    int screen_width = SCREEN_W, screen_height = SCREEN_H;
    int world_width = LEVEL_W, world_height = LEVEL_H;
};
