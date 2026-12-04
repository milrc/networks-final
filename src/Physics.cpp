#include <vector>
#include "Physics.hpp"
#include "RigidBody.hpp"

Physics::Physics() {}

Physics& Physics::GetInstance() {
    static Physics instance; 
    return instance;
}

void Physics::AddRigidBody(RigidBody* object) {
    Objects.emplace(object);
}

void Physics::RemoveRigidBody(RigidBody* object) {
    Objects.erase(object);
}

void Physics::Update(float delta) {
    frame++;
    for (RigidBody* rbp : Objects) {
        if (!rbp->Static) {
            rbp->Update(delta);
        }
    }
}
