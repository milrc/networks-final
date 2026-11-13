#include <algorithm>
#include <cmath>
#include <SDL2/SDL.h>
#include "Camera.hpp"
#include "RigidBody.hpp"

using namespace std;

Camera::Camera() {}

Camera& Camera::GetInstance() {
    static Camera instance; 
    return instance;
}

void Camera::setScreenSize(int w, int h) { 
    screen_width = max(1, w); 
    screen_height = max(1, h); 
    clampToWorldBounds(); 
}

void Camera::setWorldSize(int world_w, int world_h) {
    world_width = world_w;
    world_height = world_h;
    clampToWorldBounds();
}

void Camera::setLookAhead(float pixels) {lookAheadDist = pixels;}

void Camera::setFollowSmooth(float speed) {smoothSpeed = speed;}

void Camera::setStartThreshold(float start) {
    startThreshold = std::max(0.0f, start);
    if (startThreshold < stopThreshold) {
        stopThreshold = startThreshold;
    }
}

void Camera::setStopThreshold(float stop) {
    stopThreshold = std::max(0.0f, stop);
    if (startThreshold < stopThreshold) {
        startThreshold = stopThreshold;
    }
}

// Wrapper to set both thresholds
void Camera::setMoveThresholds(float start, float stop) {
    startThreshold = max<float>(0.0, start);
    stopThreshold = max<float>(0.0, stop);
    if (startThreshold < stopThreshold) {
        startThreshold = stopThreshold;
    }
}

void Camera::setTurnDelay(float seconds) {turnDelay = seconds;}

void Camera::setRecenterSmooth(float speed) {recenterSmooth = speed;}

void Camera::setLookSmooth(float speed) {lookAheadSmooth = speed;}

void Camera::setMaxLookAheadSpeed(float speed) {maxSpeed = max<float>(0.0, speed);}

void Camera::setVerticalDeadZone(float up, float down) {
    deadZoneUp = max<float>(0.0, up);
    deadZoneDown = max<float>(0.0, down);
}

void Camera::setVerticalSmooth(float normal, float falling) {
    verticalSmooth = normal;
    fallSmooth = falling;
}

// Camera X in world space
float Camera::getCameraX() const {return cameraX;}

// Camera Y in world space
float Camera::getCameraY() const {return cameraY;}

void Camera::follow(const RigidBody* t) {
    target = t;
    snapToTarget();
}

void Camera::snapToTarget() {
    if (!target) return;
    Vector2 c = target->Center();
    snapTo(c.x, c.y);
}

void Camera::update(float dt) {
    if (!target || dt <= 0.0) return;

    Vector2 c = target->Center();
    updateX(c.x, target->Velocity.x, dt);
    updateY(c.y, target->Velocity.y, target->Grounded, dt);
    clampToWorldBounds();
}

void Camera::SnapToInterval(int interval) {
    Point position = Point(round(cameraX), round(cameraY)).SnapToInterval(interval);
    cameraX = position.x;
    cameraY = position.y;
}

void Camera::snapTo(float targetX, float targetY) {
    cameraX = targetX - halfScreenWidth();
    lookAhead = 0.0;
    turnTimer = 0.0;
    facingDir = DIRECTION_STOPPED;
    pendingDir = DIRECTION_STOPPED;
    moveDir = DIRECTION_STOPPED;

    anchorY = targetY;
    cameraY = targetY - halfScreenHeight();
    clampToWorldBounds();
}

void Camera::updateX(float targetX, float targetVx, float dt) {
    Camera::DIRECTION currentMoveDirection = movementDir(targetVx);
    float speedScale = movementSpeedScale(targetVx); // 0-1 scale
    float desiredOffset = updateDesiredOffset(currentMoveDirection, speedScale, dt);
    bool recentering = (desiredOffset == 0.0);
    float speed = recentering ? recenterSmooth : lookAheadSmooth;
    bool reversingLook = (lookAhead * desiredOffset < 0.0);
    
    // Slow down reversal flips
    if (reversingLook) speed *= reverseLookDamping; // Less jarring transition
    lookAhead = smoothToward(lookAhead, desiredOffset, speed, dt);
    
    float desiredX = (targetX - halfScreenWidth()) + lookAhead; // center target then lead offset

    cameraX = smoothToward(cameraX, desiredX, smoothSpeed, dt);
}

// SDL coordinates: +Y is down, so positive Vy means falling.
// Only re-frame vertically on landing, or when the target leaves the dead zone mid-air,
// so ordinary jumps don't bob the camera.
void Camera::updateY(float targetY, float targetVy, bool grounded, float dt) {
    if (grounded) {
        anchorY = targetY;                    // Landed: re-frame on this platform
    } else if (targetY < anchorY - deadZoneUp) {
        anchorY = targetY + deadZoneUp;       // Went above the dead zone
    } else if (targetY > anchorY + deadZoneDown) {
        anchorY = targetY - deadZoneDown;     // Fell below the dead zone
    }

    bool falling = !grounded && targetVy > 0.0;
    float speed = falling ? fallSmooth : verticalSmooth;
    cameraY = smoothToward(cameraY, anchorY - halfScreenHeight(), speed, dt);
}

// Convert world rect to camera space
SDL_Rect Camera::worldToScreenRect(const SDL_Rect& worldRect) const {
    SDL_Rect screenRect = worldRect;
    screenRect.x = (int)round((float)worldRect.x - cameraX);
    screenRect.y = (int)round((float)worldRect.y - cameraY);
    return screenRect;
}

// Convert world x to camera space
int Camera::worldToScreenX(float worldX) const {
    return (int)round(worldX - cameraX);
}

// Convert world y to camera space
int Camera::worldToScreenY(float worldY) const {
    return (int)round(worldY - cameraY);
}

float Camera::halfScreenWidth() const {
    return (float)screen_width * 0.5;
}

float Camera::halfScreenHeight() const {
    return (float)screen_height * 0.5;
}

Camera::DIRECTION Camera::movementDir(float playerVelocityX) {
    
    float absVelocityX = fabs(playerVelocityX);

    if (moveDir == DIRECTION_STOPPED) {
        if (absVelocityX >= startThreshold) {
            moveDir = (playerVelocityX >= 0.0) ? DIRECTION_RIGHT : DIRECTION_LEFT;
        }
        return moveDir;
    }

    if (absVelocityX <= stopThreshold) {
        moveDir = DIRECTION_STOPPED;
        return moveDir;
    }

    // Decide direction based on player's velocity
    if (playerVelocityX >= startThreshold) moveDir = DIRECTION_RIGHT;
    else if (playerVelocityX <= -startThreshold) moveDir = DIRECTION_LEFT;
    return moveDir;
}

float Camera::updateDesiredOffset(Camera::DIRECTION currentMoveDirection, float speedScale, float dt) {

    // Player reverse direction
    if (turnTimer <= 0.0 && currentMoveDirection != DIRECTION_STOPPED && facingDir != DIRECTION_STOPPED && currentMoveDirection != facingDir) {
        pendingDir = currentMoveDirection;
        turnTimer = turnDelay;
    }

    // Player returns direction to camera's direction
    if (turnTimer > 0.0 && currentMoveDirection != DIRECTION_STOPPED && currentMoveDirection == facingDir) {
        turnTimer = 0.0;
    }

    // While the turn delay is active, keep look ahead centered
    if (turnTimer > 0.0) {
        turnTimer -= dt;
        if (turnTimer <= 0.0) {
            facingDir = pendingDir; // allow look ahead to flip after delay
        }
        return 0.0;
    }

    if (currentMoveDirection == DIRECTION_STOPPED) { // keep look ahead centered
        return 0.0;
    }

    facingDir = currentMoveDirection;
    return (float)facingDir * lookAheadDist * speedScale;
}

float Camera::smoothToward(float current, float target, float speed, float dt) {
    float t = 1.0 - exp(-speed * dt);
    return current + (target - current) * t;
}

// Scale velocity on a 0-1 scale
float Camera::movementSpeedScale(float vx) const {
    if (maxSpeed <= 0.0) return 1.0;
    float s = fabs(vx) / maxSpeed;
    return clamp<float>(s, 0.0, 1.0);
}

// Camera stays within world X bounds
float Camera::maxCameraX() const { 
    return max<float>(0.0, (float)world_width - (float)screen_width);
}

// Camera stays within world Y bounds
float Camera::maxCameraY() const {
    return max<float>(0.0, (float)world_height - (float)screen_height);
}

void Camera::clampToWorldBounds() {
    if (world_width > 0) cameraX = clamp<float>(cameraX, 0.0, maxCameraX());
    if (world_height > 0) cameraY = clamp<float>(cameraY, 0.0, maxCameraY());
}
