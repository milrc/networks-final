#include "Actor.hpp"

#include <SDL2/SDL.h>
#include <string>

#include "ChatLog.hpp"
#include "Math.hpp"
#include "Peer.hpp"
#include "RigidBody.hpp"
#include "Camera.hpp"
#include "Sprite.hpp"
#include "Player.hpp"

Actor::Actor(unsigned int id, SDL_Renderer* renderer) : Character(renderer, id) {
    ID = id;
    Body = new RigidBody({0, 400}, Character.Body.Size().x, Character.Body.Size().y, false);
    Body->Parent = this;
    Chat = new ChatLog(renderer);
    Character.Following = Body;
    lerpValue = 0.5; // halfway to next position
}

void Actor::Update(float delta) {
    Chat->Update();
    // 
    Body->Position.Lerp(lastKnownPos, lerpValue);
    Body->Velocity.Lerp(lastKnownVelocity, lerpValue);
    // Body->Position = lastKnownPos;
}

void Actor::Draw() {
    Point cameraSpacePosition = Camera::GetInstance().WorldToScreenPoint(Body->Position);
    Character.Move(cameraSpacePosition);
    Character.Draw();

    Chat->Position = cameraSpacePosition + Point(0, -48) + Point(Body->Width/2, Body->Height/2);
    Chat->Draw();
}

void Actor::ParseStatus(std::string payload) {
    UpdateGiftSprite(payload[0] == '1');
}

void Actor::UpdateGiftSprite(bool gifting) {
    Gifting = gifting;
    if (Gifting) {
        Character.OfferHat();
    } else {
        Character.CapHat();
    }
}

void Actor::ParseTransform(std::string payload) {
    //check if this actor has been placed before and if not, move immediately
    lastKnownPos = Vector2::FromString(payload.substr(0, 16));
    lastKnownVelocity = Vector2::FromString(payload.substr(17, 16));
}

void Actor::ImmediateTransform(std::string payload) {
    ParseTransform(payload);
    Body->FromString(payload);
}

void Actor::HandlePlayerTouch(Player* player) {
    //if we are gifting and the player doesn't have a hat
    if (Gifting && Character.Hat != nullptr && player->Character.Hat == nullptr) {
        //Accept gift
        Peer::GetInstance().SendToAll({Packet::GIFT_ACCEPT, ID, ""}, true);

        //say thanks
        std::string thanks = "THANK YOU";
        std::cout << Peer::GetInstance().ID << ": " << thanks << '\n';
        player->Chat->Add(thanks);
        Peer::GetInstance().SendToAll({Packet::MESSAGE, Peer::GetInstance().ID, thanks}, true);

        //give the hat
        player->Character.Hat = Character.Hat;
        Character.Hat = nullptr;
    } else if (Gifting && Character.Hat != nullptr && player->Gifting && player->Character.Hat != nullptr) { //we want to trade
        //Accept gift
        Peer::GetInstance().SendToAll({Packet::GIFT_ACCEPT, ID, ""}, true);

        //say thanks
        std::string thanks = "THANK YOU";
        std::cout << Peer::GetInstance().ID << ": " << thanks << '\n';
        player->Chat->Add(thanks);
        Peer::GetInstance().SendToAll({Packet::MESSAGE, Peer::GetInstance().ID, thanks}, true);

        //trade hats
        Sprite* temp = Character.Hat;
        Character.Hat = player->Character.Hat; //take theirs
        player->Character.Hat = temp; //give ours
    }
}

Actor::~Actor() {
    delete Body;
    delete Chat;
}
