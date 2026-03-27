#include "entities/Player.h"

#include <algorithm>

#include "Config.h"

void Player::Reset(Vector2 position)
{
    position_ = position;
    previousPosition_ = position;
    velocity_ = {0.0f, 0.0f};
    jetpackTimer_ = 0.0f;
}

void Player::Update(float deltaTime)
{
    previousPosition_ = position_;

    float moveInput = 0.0f;
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
    {
        moveInput -= 1.0f;
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
    {
        moveInput += 1.0f;
    }

    velocity_.x = moveInput * Config::PlayerMoveSpeed;

    if (jetpackTimer_ > 0.0f)
    {
        jetpackTimer_ = std::max(0.0f, jetpackTimer_ - deltaTime);
        velocity_.y = Config::JetpackLiftSpeed;
        if (jetpackTimer_ <= 0.0f)
        {
            velocity_.y = 0.0f;
        }
    }
    else
    {
        velocity_.y += Config::Gravity * deltaTime;
    }

    position_.x += velocity_.x * deltaTime;
    position_.y += velocity_.y * deltaTime;

    WrapHorizontal();
}

void Player::Bounce(float jumpSpeed)
{
    velocity_.y = jumpSpeed;
}

void Player::ActivateJetpack()
{
    jetpackTimer_ = Config::JetpackDuration;
    velocity_.y = Config::JetpackLiftSpeed;
}

void Player::SnapToTop(float platformTopY)
{
    position_.y = platformTopY - Config::PlayerHeight;
}

void Player::Draw(float cameraY) const
{
    const float screenX = position_.x;
    const float screenY = position_.y - cameraY;
    const float centerX = screenX + (Config::PlayerWidth * 0.5f);
    const float centerY = screenY + (Config::PlayerHeight * 0.5f);

    if (jetpackTimer_ > 0.0f)
    {
        DrawRectangleRounded(
            {screenX - 8.0f, screenY + 10.0f, 10.0f, 22.0f},
            0.35f,
            4,
            {213, 71, 51, 255}
        );
        DrawRectangleRounded(
            {screenX + Config::PlayerWidth - 2.0f, screenY + 10.0f, 10.0f, 22.0f},
            0.35f,
            4,
            {213, 71, 51, 255}
        );
        DrawTriangle(
            {centerX - 5.0f, screenY + Config::PlayerHeight + 8.0f},
            {centerX + 5.0f, screenY + Config::PlayerHeight + 8.0f},
            {centerX, screenY + Config::PlayerHeight + 24.0f},
            {255, 161, 69, 255}
        );
    }

    DrawEllipse(
        static_cast<int>(centerX),
        static_cast<int>(centerY),
        static_cast<int>(Config::PlayerWidth * 0.48f),
        static_cast<int>(Config::PlayerHeight * 0.46f),
        {144, 224, 112, 255}
    );
    DrawEllipseLines(
        static_cast<int>(centerX),
        static_cast<int>(centerY),
        static_cast<int>(Config::PlayerWidth * 0.48f),
        static_cast<int>(Config::PlayerHeight * 0.46f),
        BLACK
    );

    DrawCircleV({centerX - 8.0f, screenY + 18.0f}, 3.5f, BLACK);
    DrawCircleV({centerX + 8.0f, screenY + 18.0f}, 3.5f, BLACK);
    DrawLineEx({centerX - 9.0f, screenY + 31.0f}, {centerX + 9.0f, screenY + 31.0f}, 2.0f, BLACK);
    DrawLineEx({centerX, screenY + 16.0f}, {centerX - 3.0f, screenY + 26.0f}, 2.0f, BLACK);
    DrawLineEx({centerX - 6.0f, screenY + 5.0f}, {centerX + 2.0f, screenY - 2.0f}, 2.0f, BLACK);
}

Rectangle Player::GetBounds() const
{
    return {position_.x, position_.y, Config::PlayerWidth, Config::PlayerHeight};
}

Vector2 Player::GetPosition() const
{
    return position_;
}

float Player::GetBottom() const
{
    return position_.y + Config::PlayerHeight;
}

float Player::GetPreviousBottom() const
{
    return previousPosition_.y + Config::PlayerHeight;
}

bool Player::IsFalling() const
{
    return velocity_.y > 0.0f && jetpackTimer_ <= 0.0f;
}

void Player::WrapHorizontal()
{
    if (position_.x + Config::PlayerWidth < 0.0f)
    {
        position_.x = static_cast<float>(Config::ScreenWidth);
    }
    else if (position_.x > static_cast<float>(Config::ScreenWidth))
    {
        position_.x = -Config::PlayerWidth;
    }
}
