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

    Peer peer;

    SDL_Event event;
    Player player = Player("Player.bmp", renderer, &peer);
    std::unordered_map<unsigned int, Actor> actors;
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

        peer.Process();

        Physics::GetInstance().Update(1.0/60.0); // update all rigidbodies, including the boxes
        player.Update(1.0/60.0);
        Camera::GetInstance().Update(1.0/60.0);
        // Camera::GetInstance().SnapToInterval(GRID_SIZE);

        SDL_SetRenderDrawColor(renderer, BLACK, 0xFF);
        SDL_RenderClear(renderer);

        for (Box& b : boxes)
            b.Draw();
        player.Draw();
        for (auto& pair : actors) {
            pair.second.Draw();
        }

        // Present renderer
        SDL_RenderPresent(renderer);

        // Tell peers where we are
        peer.SendToAll({Packet::TYPE::TRANSFORM_UPDATE, peer.ID, player.Body->Position.ToString()+player.Body->Velocity.ToString()});

        // Report network changes
        Packet packet;
        while (peer.Poll(packet)) {
            if (packet.from == peer.ID) {
                continue; //if this is our message: skip it
            }
            switch (packet.type) {
                case Packet::PEER_JOIN:
                    std::cout << "Peer (" << packet.from << ") joined.\n";
                    actors.try_emplace(packet.from, packet.from, "Player.bmp", renderer);
                    break;
                case Packet::PEER_LEFT:
                    std::cout << "Peer (" << packet.from << ") left.\n";
                    actors.erase(packet.from);
                    break;
                case Packet::MESSAGE:
                    std::cout << packet.from << ": " << packet.payload << '\n';
                    actors.at(packet.from).Chat->Add(packet.payload);
                    break;
                case Packet::TRANSFORM_UPDATE:
                    if (!actors.contains(packet.from)) // received update before we received a join
                        actors.try_emplace(packet.from, packet.from, "Player.bmp", renderer);

                    actors.at(packet.from).Body->Position = Vector2::FromString(packet.payload.substr(0, 16));
                    actors.at(packet.from).Body->Velocity = Vector2::FromString(packet.payload.substr(17, 16));
                    break;
            }
        }

        SDL_Delay(1000/60); //ms per second / frames per second = ms per frame
    }

    cleanup(window, renderer);

    return 0;
}
