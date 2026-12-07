#include "ChatLog.hpp"
#include "Math.hpp"
#include "Physics.hpp"
#include "RigidBody.hpp"
#include "Player.hpp"
#include "Camera.hpp"
#include "SDL_keycode.h"
#include "Sprite.hpp"
#include "TextInput.hpp"
#include "Peer.hpp"
#include <SDL2/SDL.h>
#include <string>

Player::Player(std::string filename, SDL_Renderer* renderer, Peer* _peer) : Character(renderer, filename), peer(_peer) {
    Body = new RigidBody({0, 400}, Character.Size().x, Character.Size().y, false);
    textInput = new TextInput(renderer);
    Chat = new ChatLog(renderer);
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
    if (AcceptingTextInput) {
        if (event.type == SDL_KEYDOWN && event.key.repeat == 0 && key == SDLK_RETURN) {//enter
            //exit text input
            AcceptingTextInput = false;
            if (textInput->GetText().length() > 1) {
                std::string message = textInput->GetText().substr(1); //strip 1
                Chat->Add(message);
                std::cout << peer->ID << ": " << message << '\n';
                peer->SendToAll(Packet({Packet::TYPE::MESSAGE, peer->ID, message}), true);
            }
            textInput->ClearText();
        } else {
            textInput->Input(event);
        }
    } else {
        if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
            if (key == SDLK_a || key == SDLK_LEFT)
                MoveLeft = true;
            else if (key == SDLK_d || key == SDLK_RIGHT)
                MoveRight = true;
            else if (key == SDLK_w || key == SDLK_UP || key == SDLK_SPACE)
                MoveUp = true;
            else if (key == SDLK_s || key == SDLK_DOWN)
                MoveDown = true;
            else if (key == SDLK_RETURN) {//enter
                //capture text input
                textInput->SetText(">");
                AcceptingTextInput = true;
                MoveUp = false; MoveDown = false; MoveLeft = false; MoveRight = false; //clear input
            }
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
    Point cameraSpacePosition = Camera::GetInstance().WorldToScreenPoint(Body->Position);
    Character.Move(cameraSpacePosition);
    Character.Draw();

    textInput->Position = cameraSpacePosition + Point(0, Body->Height) + Point(Body->Width/2, Body->Height/2);
    textInput->Draw();

    Chat->Position = cameraSpacePosition + Point(0, -25) + Point(Body->Width/2, Body->Height/2);
    Chat->Update();
    Chat->Draw();
}

Player::~Player() {
    delete textInput;
    delete Chat;
}