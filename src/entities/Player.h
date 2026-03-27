#pragma once

#include <raylib.h>

class Player
{
public:
    void Reset(Vector2 position);
    void Update(float deltaTime);
    void Bounce(float jumpSpeed);
    void ActivateJetpack();
    void SnapToTop(float platformTopY);
    void Draw(float cameraY) const;

    [[nodiscard]] Rectangle GetBounds() const;
    [[nodiscard]] Vector2 GetPosition() const;
    [[nodiscard]] float GetBottom() const;
    [[nodiscard]] float GetPreviousBottom() const;
    [[nodiscard]] bool IsFalling() const;

private:
    void WrapHorizontal();

    Vector2 position_ {};
    Vector2 previousPosition_ {};
    Vector2 velocity_ {};
    float jetpackTimer_ {0.0f};
};
