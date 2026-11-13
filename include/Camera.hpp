/*
Credit Patrick Murphy
https://github.com/pdmurphy2
*/

#pragma once
#include "Global.h"
#include <algorithm>
#include <cmath>
#include <SDL2/SDL.h>

class RigidBody;

class Camera {
public:
    Camera();

    // Delete copy constructor and assignment operator to prevent duplication
    Camera(const Camera&) = delete;
    Camera& operator=(const Camera&) = delete;

    // Delete move constructor and move assignment operator
    Camera(Camera&&) = delete;
    Camera& operator=(Camera&&) = delete;

    static Camera& GetInstance();

    // Target the camera follows (non-owning). Pass nullptr to stop following.
    void follow(const RigidBody* target);
    void snapToTarget(); // Jump straight to the target with no smoothing
    void update(float dt);

    void SnapToInterval(int interval);
    void setScreenSize(int w, int h);
    void setWorldSize(int world_w, int world_h);
    void setLookAhead(float pixels);
    void setFollowSmooth(float speed);
    void setStartThreshold(float startThreshold); // Look ahead when player reaches start velocity
    void setStopThreshold(float stopThreshold); // Look ahead stops when player reaches stop velocity
    void setMoveThresholds(float start, float stop);
    void setTurnDelay(float seconds);
    void setRecenterSmooth(float speed);
    void setLookSmooth(float speed);
    void setMaxLookAheadSpeed(float speed);
    void setVerticalDeadZone(float up, float down); // How far the target can move vertically mid-air before the camera follows
    void setVerticalSmooth(float normal, float falling);
    float getCameraX() const; // camera X in world
    float getCameraY() const; // camera Y in world

    SDL_Rect worldToScreenRect(const SDL_Rect& worldRect) const;  // Convert world rect to screen
    int worldToScreenX(float worldX) const;  // Convert world x to screen
    int worldToScreenY(float worldY) const;  // Convert world y to screen

private:

    enum DIRECTION { // Direction state for look ahead
        DIRECTION_LEFT = -1,
        DIRECTION_STOPPED = 0,
        DIRECTION_RIGHT = 1
    };

    void snapTo(float targetX, float targetY);
    void updateX(float targetX, float targetVx, float dt);
    void updateY(float targetY, float targetVy, bool grounded, float dt);

    float halfScreenWidth() const;
    float halfScreenHeight() const;
    Camera::DIRECTION movementDir(float playerVelocityX);
    float updateDesiredOffset(DIRECTION currentMoveDirection, float speedScale, float dt);
    static float smoothToward(float current, float target, float speed, float dt);
    float movementSpeedScale(float vx) const; // Scale velocity 0-1
    float maxCameraX() const; // Max x so screen's right edge doesn't go past world's edge
    float maxCameraY() const; // Max y so screen's bottom edge doesn't go past world's edge
    void clampToWorldBounds();

    const RigidBody* target = nullptr;

    int screen_width = SCREEN_W, screen_height = SCREEN_H;
    int world_width = LEVEL_W, world_height = LEVEL_H;

    float cameraX = 0.0f;
    float lookAhead = 0.0f; // Look ahead offset
    float lookAheadDist = 100.0f; // Max look ahead

    float startThreshold = 24.0f;
    float stopThreshold = 12.0f;
    float maxSpeed = 400.0f;

    float turnDelay = 0.6f;
    float turnTimer = 0.0f;

    float lookAheadSmooth = 8.0f;
    float smoothSpeed = 7.0f;
    float recenterSmooth = 5.0f;
    float reverseLookDamping = 0.2f;

    DIRECTION facingDir = DIRECTION_STOPPED;
    DIRECTION pendingDir = DIRECTION_STOPPED; // Direction for turning camera around
    DIRECTION moveDir = DIRECTION_STOPPED;

    float cameraY = 0.0f;
    float anchorY = 0.0f;        // World Y the camera is framing
    float deadZoneUp = 120.0f;   // Distance above the anchor before the camera follows mid-air
    float deadZoneDown = 60.0f;  // Distance below the anchor before the camera follows mid-air
    float verticalSmooth = 4.0f;
    float fallSmooth = 10.0f;    // Faster catch-up while falling
};
