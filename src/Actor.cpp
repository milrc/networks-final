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

Actor::Actor(unsigned int id, SDL_Renderer* renderer) : Character(renderer, idleTexture) {
    ID = id;
    Body = new RigidBody({0, 400}, Character.Size().x, Character.Size().y, false);
    Body->Parent = this;
    Chat = new ChatLog(renderer);
}

void Actor::Update(float delta) {
    Chat->Update();
}

void Actor::Draw() {
    Point cameraSpacePosition = Camera::GetInstance().WorldToScreenPoint(Body->Position);
    Character.Move(cameraSpacePosition);
    Character.Draw();

    Chat->Position = cameraSpacePosition + Point(0, -25) + Point(Body->Width/2, Body->Height/2);
    Chat->Draw();
}

void Actor::ParseStatus(std::string payload) {
    UpdateGiftSprite(payload[0] == '1');
}

void Actor::UpdateGiftSprite(bool gifting) {
    Gifting = gifting;
    if (Gifting) {
        Character.SetTexture(giftingTexture);
    } else {
        Character.SetTexture(idleTexture);
    }
}

void Actor::ParseTransform(std::string payload) {
    Body->FromString(payload);
}

void Actor::HandlePlayerTouch(Player* player) {
    if (Gifting && !player->Gifting) {
        //Accept gift
        Peer::GetInstance().SendToAll({Packet::GIFT_ACCEPT, ID, ""}, true);

        std::string thanks = "THANK YOU";
        std::cout << Peer::GetInstance().ID << ": " << thanks << '\n';
        player->Chat->Add(thanks);
        Peer::GetInstance().SendToAll({Packet::MESSAGE, Peer::GetInstance().ID, thanks}, true);
    }
}

Actor::~Actor() {
    delete Body;
    delete Chat;
}
