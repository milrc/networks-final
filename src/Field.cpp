#include "Field.hpp"
#include "Sprite.hpp"
#include "Global.h"
#include "Camera.hpp"

#include <format>

Field::Field(SDL_Renderer* renderer, int seed) {
    this->renderer = renderer;
    this->seed = seed;
    int fieldWidth = LEVEL_W/PIXEL_SCALING/spriteSize.first;
    int fieldHeight = LEVEL_H/PIXEL_SCALING/spriteSize.second;

    CreateField(fieldWidth, fieldHeight);
}

void Field::CreateField(int width, int height) {
    // creat field down width across height

    for(int w = 0; w < width; w++){
        for(int h = 0; h < height; h++) {
            Sprite spr(this->renderer, "terrain/forest_"+std::format("{:1}", ((w*seed) + (h/seed))%5)+".bmp");
            spr.Move({(w*spriteSize.first)*PIXEL_SCALING, (h*spriteSize.second)*PIXEL_SCALING});
            fieldSprites.push_back(spr);
        }
    }
}

void Field::Draw() {
    for(Sprite spr : fieldSprites) {
        Point sprPos = Camera::GetInstance().WorldToScreenPoint(spr.GetPosition());
        spr.Move(sprPos);
        spr.Draw({spriteSize.first*PIXEL_SCALING, spriteSize.second*PIXEL_SCALING}, 0.0, false);
    }
}