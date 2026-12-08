#include "Player.hpp"

#include <SDL2/SDL.h>
#include <string>

#include "ChatLog.hpp"
#include "Math.hpp"
#include "Packet.hpp"
#include "RigidBody.hpp"
#include "Camera.hpp"
#include "SDL_keycode.h"
#include "Sprite.hpp"
#include "TextInput.hpp"
#include "Peer.hpp"
#include "Node.hpp"

Player::Player(SDL_Renderer* renderer) : Character(renderer, idleTexture) {
    Body = new RigidBody({0, 400}, Character.Size().x, Character.Size().y, false);
    Body->Parent = this;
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
                std::string message = textInput->GetText().substr(1); //strip carat
                Chat->Add(message);
                std::cout << Peer::GetInstance().ID << ": " << message << '\n';
                Peer::GetInstance().SendToAll(Packet({Packet::TYPE::MESSAGE, Peer::GetInstance().ID, message}), true);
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
            else if (key == SDLK_e || key == SDLK_g) {
                if (!Gifting) {
                    // if didn't used to be gifting: send update
                    UpdateGiftSprite(true);
                    Peer::GetInstance().SendToAll(Packet(Packet::STATUS_CHANGE, Peer::GetInstance().ID, "1"), true);
                } 
            } else if (key == SDLK_RETURN) {//enter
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
            else if (key == SDLK_e || key == SDLK_g) {
                if (Gifting) { // if used to be gifting: send update
                    UpdateGiftSprite(false);
                    Peer::GetInstance().SendToAll(Packet(Packet::STATUS_CHANGE, Peer::GetInstance().ID, "0"), true);
                }
            }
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

void Player::UpdateGiftSprite(bool gifting) {
    Gifting = gifting;
    if (Gifting) {
        Character.SetTexture(giftingTexture);
    } else {
        Character.SetTexture(idleTexture);
    }
}

Player::~Player() {
    delete textInput;
    delete Chat;
}