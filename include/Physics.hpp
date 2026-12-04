#pragma once
#include <unordered_set>
#include "RigidBody.hpp"

//Engine singleton
class Physics{
public:
    Physics();
    
    // Delete copy constructor and assignment operator to prevent duplication
    Physics(const Physics&) = delete;
    Physics& operator=(const Physics&) = delete;
    
    // Delete move constructor and move assignment operator
    Physics(Physics&&) = delete;
    Physics& operator=(Physics&&) = delete;

    static Physics& GetInstance();

    std::unordered_set<RigidBody*> Objects;
    long int frame = 0;

    void AddRigidBody(RigidBody* object);
    void RemoveRigidBody(RigidBody* object);
    void Update(float delta);
};