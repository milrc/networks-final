#include "Math.hpp"
#include "Physics.hpp"
#include "RigidBody.hpp"
#include "Player.hpp"
#include "Camera.hpp"
#include "Sprite.hpp"
#include <SDL2/SDL.h>
#include <string>

Player::Player(std::string filename, SDL_Renderer* renderer) : Character(renderer, filename) {
    Body = new RigidBody({0, 400}, Character.Size().x, Character.Size().y, false);
}

Vector2 Player::MovementDirection() {
    //If SOCD or no input: don't move
    Vector2 dir = {0, 0};
    if (MoveRight) dir.x += 1.0;
    if (MoveLeft) dir.x += -1.0;
    if (MoveUp) dir.y += -1.0;
    if (MoveDown) dir.y += 1.0;

    //normalize so diagonal is not longer
    if (dir.Length() > 1.0)
        dir /= dir.Length();

    return dir;
}

void Player::Input(SDL_Event event) {
    SDL_Keycode key = event.key.keysym.sym;
    if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
        if (key == SDLK_a || key == SDLK_LEFT)
            MoveLeft = true;
        else if (key == SDLK_d || key == SDLK_RIGHT)
            MoveRight = true;
        else if (key == SDLK_w || key == SDLK_UP || key == SDLK_SPACE)
            MoveUp = true;
        else if (key == SDLK_s || key == SDLK_DOWN)
            MoveDown = true;
    } else if (event.type == SDL_KEYUP) {
        if (key == SDLK_a || key == SDLK_LEFT)
            MoveLeft = false;
        else if (key == SDLK_d || key == SDLK_RIGHT)
            MoveRight = false;
        else if (key == SDLK_w || key == SDLK_UP || key == SDLK_SPACE)
            MoveUp = false;
        else if (key == SDLK_s || key == SDLK_DOWN)
            MoveDown = false;
    }
}

void Player::Move(float delta) {
    //Move velocity towards where the player wants to go
    Body->Velocity = Body->Velocity.Lerp(MovementDirection() * MAX_SPEED, delta);
    Body->Velocity = Body->Velocity.MoveTowards(MovementDirection() * MAX_SPEED, delta * ACCELERATION);
}

void Player::Update(float delta) {
    Move(delta);
}

void Player::Draw() {
    Character.Move(Camera::GetInstance().WorldToScreenPoint(Body->Position));
    Character.Draw();
}