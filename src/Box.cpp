#include "Box.hpp"
#include "Camera.hpp"

Box::Box(Vector2 _position, float width, float height, bool _static, uint8_t _r, uint8_t _g, uint8_t _b, SDL_Renderer* _renderer) {
    Body = new RigidBody(_position, width, height, _static);
    renderer = _renderer;
    r = _r;
    g = _g;
    b = _b;
}

void Box::Draw() {
    // Convert block from world space to screen space using camera conversion.
    SDL_Rect blockScreenRect = Camera::GetInstance().WorldToScreenRect(Body->GetRect());
    
    // Skip drawing if the block is fully off screen
    if (blockScreenRect.x + blockScreenRect.w < 0 || blockScreenRect.x > SCREEN_W ||
        blockScreenRect.y + blockScreenRect.h < 0 || blockScreenRect.y > SCREEN_H) return;
    
    // Reset fill color for the block
    SDL_SetRenderDrawColor(renderer, r, g, b, 255);
    SDL_RenderFillRect(renderer, &blockScreenRect);
}
