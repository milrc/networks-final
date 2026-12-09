#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include <vector>
#include <unordered_map>

#include "Actor.hpp"
#include "Math.hpp"
#include "Packet.hpp"
#include "Player.hpp"
#include "Camera.hpp"
#include "RigidBody.hpp"
#include "Physics.hpp"
#include "Global.h"
#include "Box.hpp"
#include "Peer.hpp"
#include "Field.hpp"

using namespace std;

int error(string s) {
    cerr << s << "! SDL Error: " << SDL_GetError() << endl;
    return -1;
}

int init(SDL_Window* &window, SDL_Renderer* &renderer) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return error("SDL could not initialize");

    // Create window
    window = SDL_CreateWindow("Networks", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_W, SCREEN_H, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (window == NULL) return error("Window could not be created");
    
    // Create renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) return error("Renderer could not be created");

    SDL_RenderSetLogicalSize(renderer, SCREEN_W, SCREEN_H);

    if (TTF_Init() < 0) return error("SDL_ttf could not initialize!");

    return 0;
}

void cleanup(SDL_Window* &window, SDL_Renderer* &renderer) {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(int argc, char* args[]) {
    SDL_Window* window;
    SDL_Renderer* renderer;
    
    if (init(window, renderer) != 0)
        return -1;

    Peer::GetInstance().Init();

    SDL_Event event;
    Player player = Player(renderer);
    std::unordered_map<unsigned int, Actor> actors;
    Field field(renderer, 121026);
    std::vector<Box> boxes = {
        Box({200, 390}, 80, 40, true, GRAY, renderer),  // box 1
        Box({500, 360}, 80, 80, true, GRAY, renderer), // box 2
        Box({900, 420}, 120, 20, true, GRAY, renderer), // box 3
        Box({0, LEVEL_H - 10}, LEVEL_W, 10, true, GRAY, renderer), // floor
        Box({0, 0}, 10, LEVEL_H, true, GRAY, renderer), // leftWall
        Box({LEVEL_W - 10, 0}, 10, LEVEL_H, true, GRAY, renderer) // rightWall
    };

    Camera::GetInstance().Follow(player.Body);

    // Main loop
    bool running = true;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
                break;
            }
            player.Input(event);
        }

        Peer::GetInstance().Process();

        Physics::GetInstance().Update(1.0/60.0);
        player.Update(1.0/60.0);
        Camera::GetInstance().Update(1.0/60.0);
        for (auto& pair : actors)
            pair.second.Update(1.0/60.0);

        SDL_SetRenderDrawColor(renderer, BLACK, 0xFF);
        SDL_RenderClear(renderer);

        field.Draw();
        for (Box& b : boxes)
            b.Draw();
        for (auto& pair : actors)
            pair.second.Draw();
        player.Draw();

        // Present renderer
        SDL_RenderPresent(renderer);

        // Tell peers where we are
        Peer::GetInstance().SendToAll({Packet::TYPE::TRANSFORM_UPDATE, Peer::GetInstance().ID, player.Body->ToString()});

        // Report network changes
        Packet packet;
        while (Peer::GetInstance().Poll(packet)) {
            if (packet.from == Peer::GetInstance().ID) {
                continue; //if this is our message: skip it
            }
            if (packet.type == Packet::PEER_JOIN) {
                std::cout << "Peer (" << packet.about << ") joined.\n";
                actors.try_emplace(packet.about, packet.about, renderer);
            } else if (packet.type == Packet::PEER_LEFT) {
                std::cout << "Peer (" << packet.about << ") left.\n";
                actors.erase(packet.about);
            } else {
                if (packet.about == Peer::GetInstance().ID) { //about us
                    if (packet.type == Packet::FORCE_APPLIED) {
                        player.Body->AddForce(Vector2(packet.payload));
                    } else if (packet.type == Packet::GIFT_ACCEPT) {
                        std::cout << packet.from << ": " << packet.about << " accepted my gift.\n";
                        player.UpdateGiftSprite(false);
                        if (actors.at(packet.from).Character.Hat == nullptr) { //give our hat
                            actors.at(packet.from).Character.Hat = player.Character.Hat;
                            player.Character.Hat = nullptr;
                        } else { // trade the hats
                            Sprite* temp = actors.at(packet.from).Character.Hat;
                            actors.at(packet.from).Character.Hat = player.Character.Hat;
                            player.Character.Hat = temp;
                        }
                        Peer::GetInstance().SendToAll(Packet(Packet::STATUS_CHANGE, Peer::GetInstance().ID, "0"), true);
                    } 
                } else if (actors.contains(packet.about)) {// received update about someone we know
                    switch(packet.type) {
                        case Packet::MESSAGE:
                        std::cout << packet.about << ": " << packet.payload << '\n';
                        actors.at(packet.about).Chat->Add(packet.payload);
                        break;
                        case Packet::TRANSFORM_UPDATE:
                        actors.at(packet.about).ParseTransform(packet.payload);
                        break;
                        case Packet::STATUS_CHANGE:
                        actors.at(packet.about).ParseStatus(packet.payload);
                        break;
                    }
                }
            }
        }

        SDL_Delay(1000/60); //ms per second / frames per second = ms per frame
    }

    cleanup(window, renderer);

    return 0;
}
