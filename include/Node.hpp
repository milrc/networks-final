#pragma once

class Node {
public:
    Node* Parent = nullptr;
    virtual void Update(float delta) = 0;
    virtual void Draw() = 0;
};