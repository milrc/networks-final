#pragma once

#include "Sprite.hpp"
#include <vector>


class Field{
    private:
        SDL_Renderer* renderer;
        std::vector<Sprite> fieldSprites;
        int seed;
        std::pair<int, int> spriteSize{16, 16}; // width, height

    public:

        Field(SDL_Renderer* renderer, int seed);
        void CreateField(int width, int height);
        void Draw();
};