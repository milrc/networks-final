#include <algorithm>
#include <cmath>
#include <SDL2/SDL.h>
#include "Camera.hpp"
#include "Math.hpp"
#include "RigidBody.hpp"

using namespace std;

Camera::Camera() {}

Camera& Camera::GetInstance() {
    static Camera instance; 
    return instance;
}

void Camera::Follow(RigidBody* t) {
    target = t;
    SnapToTarget();
}

void Camera::SnapToTarget() {
    if (!target) return;
    Vector2 c = target->Center();
    Position = c - Vector2(halfScreenWidth(), halfScreenHeight());
}

void Camera::Update(float dt) {
    if (!target || dt <= 0.0) return;

    Vector2 desiredPosition = target->Center() - Vector2(halfScreenWidth(), halfScreenHeight());
    desiredPosition += target->Velocity.Normalized()*directionInfluence; //camera tries to lead the target
    Position = Position.Lerp(desiredPosition, dt * moveSpeed);
    clampToWorldBounds();
}

void Camera::SnapToInterval(int interval) {
    Point position = Point(Position).SnapToInterval(interval);
    Position = Vector2(position);
}

// Convert world rect to camera space
SDL_Rect Camera::WorldToScreenRect(const SDL_Rect& worldRect) const {
    SDL_Rect screenRect = worldRect;
    screenRect.x = (int)round((float)worldRect.x - Position.x);
    screenRect.y = (int)round((float)worldRect.y - Position.y);
    return screenRect;
}

Point Camera::WorldToScreenPoint(Vector2 WorldPosition) const {
    return Point(WorldPosition - Position);
}

float Camera::halfScreenWidth() const {
    return (float)screen_width * 0.5;
}

float Camera::halfScreenHeight() const {
    return (float)screen_height * 0.5;
}

void Camera::clampToWorldBounds() {
    if (world_width > 0) Position.x = clamp<float>(Position.x, 0.0, max<float>(0.0, (float)world_width - (float)screen_width));
    if (world_height > 0) Position.y = clamp<float>(Position.y, 0.0, max<float>(0.0, (float)world_height - (float)screen_height));
}
