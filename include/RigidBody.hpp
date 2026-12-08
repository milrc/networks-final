#pragma once

#include "Node.hpp"

#include <SDL2/SDL.h>

#include "Math.hpp"

class RigidBody : Node {
private:
    const float FRICTION = 3.0;
    const float PUSH_FORCE = 8192.0;

public:
    float Height;
    float Width;
    bool AffectedByGravity = false;
    Vector2 Position = {0, 0};
    Vector2 Velocity = {0, 0};
    bool Grounded = false;
    RigidBody* Floor = nullptr;
    bool Static = false;
    Node* Parent = nullptr;

    RigidBody(Vector2 position, float width, float height, bool _static);
    bool operator==(RigidBody& other);
    Vector2 GetOverlap(RigidBody other);
    bool IsColliding(RigidBody other);
    Vector2 GetNormal(RigidBody other);
    Vector2 GetPoint(RigidBody other, Vector2 normal);
    void AddForce(Vector2 Force);
    void ReactToCollision(RigidBody& other, Vector2 point, Vector2 normal, float delta);
    void Update(float delta);
    void Draw();
    Vector2 Center() const;
    Vector2 Center(Vector2 position) const;
    SDL_Rect GetRect() const;
    std::string ToString();
    void FromString(std::string payload);
    ~RigidBody();
};