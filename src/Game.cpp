#include "Game.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>

#include "Config.h"
#include "systems/CollisionSystem.h"

namespace
{
Color PlatformColor(PlatformType type, bool triggered)
{
    switch (type)
    {
    case PlatformType::Regular:
        return {106, 194, 90, 255};
    case PlatformType::Moving:
        return {72, 149, 239, 255};
    case PlatformType::Breakable:
        return {170, 121, 77, 255};
    case PlatformType::Vanishing:
        return triggered ? Color {245, 196, 95, 140} : Color {245, 196, 95, 255};
    }

    return WHITE;
}
}

Game::Game()
{
    ResetRun();
}

void Game::Update(float deltaTime)
{
    switch (state_)
    {
    case GameState::Menu:
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
        {
            BeginRun();
        }
        break;
    case GameState::Playing:
        UpdatePlaying(deltaTime);
        break;
    case GameState::GameOver:
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_R))
        {
            ResetRun();
            BeginRun();
        }
        break;
    }
}

void Game::Draw() const
{
    DrawBackground();
    DrawPlatforms();
    DrawPowerUps();
    DrawMonsters();
    player_.Draw(cameraY_);
    DrawHud();

    if (state_ == GameState::Menu)
    {
        DrawMenuOverlay();
    }
    else if (state_ == GameState::GameOver)
    {
        DrawGameOverOverlay();
    }
}

void Game::StartSmokeTestRun()
{
    ResetRun();
    BeginRun();
}

void Game::ResetRun()
{
    worldGenerator_.Reset(platforms_, powerUps_, monsters_);

    const Vector2 playerStart {
        worldGenerator_.GetStartPlatformX() + (worldGenerator_.GetStartPlatformWidth() * 0.5f) - (Config::PlayerWidth * 0.5f),
        worldGenerator_.GetStartPlatformY() - Config::PlayerHeight
    };

    player_.Reset(playerStart);
    cameraY_ = 0.0f;
    startPlayerY_ = playerStart.y;
    highestPointY_ = startPlayerY_;
    score_ = 0;
    state_ = GameState::Menu;
}

void Game::BeginRun()
{
    player_.Bounce(Config::NormalJumpSpeed);
    state_ = GameState::Playing;
}

void Game::FinishRun()
{
    bestScore_ = std::max(bestScore_, score_);
    state_ = GameState::GameOver;
}

void Game::UpdatePlaying(float deltaTime)
{
    UpdatePlatforms(deltaTime);
    UpdateMonsters(deltaTime);
    player_.Update(deltaTime);

    CollisionSystem::HandlePlatformLanding(player_, platforms_);

    if (const auto powerUp = CollisionSystem::CollectPowerUp(player_, powerUps_))
    {
        ApplyPowerUp(*powerUp);
    }

    if (CollisionSystem::CheckMonsterHit(player_, monsters_))
    {
        FinishRun();
        return;
    }

    highestPointY_ = std::min(highestPointY_, player_.GetPosition().y);
    score_ = CalculateScore();
    UpdateCamera();

    worldGenerator_.Update(cameraY_, GetClimbedHeight(), platforms_, powerUps_, monsters_);

    if (player_.GetPosition().y > cameraY_ + static_cast<float>(Config::ScreenHeight) + Config::OffscreenDeathPadding)
    {
        FinishRun();
    }
}

void Game::UpdatePlatforms(float deltaTime)
{
    for (Platform& platform : platforms_)
    {
        if (!platform.active)
        {
            continue;
        }

        if (platform.type == PlatformType::Moving)
        {
            platform.bounds.x += platform.horizontalSpeed * deltaTime;
            if (platform.bounds.x < 16.0f)
            {
                platform.bounds.x = 16.0f;
                platform.horizontalSpeed *= -1.0f;
            }
            else if (platform.bounds.x + platform.bounds.width > static_cast<float>(Config::ScreenWidth) - 16.0f)
            {
                platform.bounds.x = static_cast<float>(Config::ScreenWidth) - 16.0f - platform.bounds.width;
                platform.horizontalSpeed *= -1.0f;
            }
        }

        if (platform.type == PlatformType::Vanishing && platform.triggered)
        {
            platform.timer -= deltaTime;
            if (platform.timer <= 0.0f)
            {
                platform.active = false;
            }
        }
    }
}

void Game::UpdateMonsters(float deltaTime)
{
    for (Monster& monster : monsters_)
    {
        if (!monster.active)
        {
            continue;
        }

        monster.bounds.x += monster.horizontalSpeed * deltaTime;
        if (monster.bounds.x < 18.0f)
        {
            monster.bounds.x = 18.0f;
            monster.horizontalSpeed *= -1.0f;
        }
        else if (monster.bounds.x + monster.bounds.width > static_cast<float>(Config::ScreenWidth) - 18.0f)
        {
            monster.bounds.x = static_cast<float>(Config::ScreenWidth) - 18.0f - monster.bounds.width;
            monster.horizontalSpeed *= -1.0f;
        }
    }
}

void Game::UpdateCamera()
{
    const float targetCameraY = player_.GetPosition().y - Config::CameraFollowLine;
    cameraY_ = std::min(cameraY_, targetCameraY);
}

void Game::ApplyPowerUp(PowerUpType powerUpType)
{
    switch (powerUpType)
    {
    case PowerUpType::Spring:
        player_.Bounce(Config::SpringJumpSpeed);
        break;
    case PowerUpType::Jetpack:
        player_.ActivateJetpack();
        break;
    case PowerUpType::Trampoline:
        player_.Bounce(Config::TrampolineJumpSpeed);
        break;
    }
}

float Game::GetClimbedHeight() const
{
    return std::max(0.0f, startPlayerY_ - highestPointY_);
}

int Game::CalculateScore() const
{
    return static_cast<int>(std::lround(GetClimbedHeight() / Config::ScorePixelsPerPoint));
}

void Game::DrawBackground() const
{
    ClearBackground({251, 248, 232, 255});

    const int notebookSpacing = 46;
    const int startLine = static_cast<int>(std::floor(cameraY_ / static_cast<float>(notebookSpacing))) - 1;
    for (int line = 0; line < 24; ++line)
    {
        const float worldY = static_cast<float>((startLine + line) * notebookSpacing);
        const int screenY = static_cast<int>(worldY - cameraY_);
        DrawLine(0, screenY, Config::ScreenWidth, screenY, {188, 219, 255, 150});
    }

    DrawLine(62, 0, 62, Config::ScreenHeight, {255, 144, 144, 120});

    for (int index = 0; index < 6; ++index)
    {
        const float screenY = std::fmod((-cameraY_ * 0.35f) + (index * 170.0f), Config::ScreenHeight + 80.0f) - 40.0f;
        DrawCircleLines(410 - (index * 22), static_cast<int>(screenY), 14, {140, 176, 152, 90});
        DrawLineEx({396.0f - (index * 22), screenY}, {385.0f - (index * 22), screenY + 10.0f}, 1.5f, {140, 176, 152, 90});
    }
}

void Game::DrawPlatforms() const
{
    for (const Platform& platform : platforms_)
    {
        if (!platform.active)
        {
            continue;
        }

        Rectangle screenBounds = platform.bounds;
        screenBounds.y -= cameraY_;

        if (screenBounds.y > static_cast<float>(Config::ScreenHeight) || screenBounds.y + screenBounds.height < -30.0f)
        {
            continue;
        }

        DrawRectangleRounded(screenBounds, 0.4f, 6, PlatformColor(platform.type, platform.triggered));
        DrawRectangleLinesEx(screenBounds, 2.0f, BLACK);

        if (platform.type == PlatformType::Breakable)
        {
            DrawLineEx(
                {screenBounds.x + 12.0f, screenBounds.y + 3.0f},
                {screenBounds.x + screenBounds.width - 10.0f, screenBounds.y + screenBounds.height - 3.0f},
                2.0f,
                {116, 78, 45, 255}
            );
            DrawLineEx(
                {screenBounds.x + screenBounds.width * 0.45f, screenBounds.y + 2.0f},
                {screenBounds.x + screenBounds.width * 0.35f, screenBounds.y + screenBounds.height - 2.0f},
                2.0f,
                {116, 78, 45, 255}
            );
        }
        else if (platform.type == PlatformType::Moving)
        {
            DrawTriangle(
                {screenBounds.x + 12.0f, screenBounds.y - 5.0f},
                {screenBounds.x + 24.0f, screenBounds.y - 12.0f},
                {screenBounds.x + 24.0f, screenBounds.y + 2.0f},
                BLACK
            );
        }
    }
}

void Game::DrawPowerUps() const
{
    for (const PowerUp& powerUp : powerUps_)
    {
        if (!powerUp.active)
        {
            continue;
        }

        Rectangle screenBounds = powerUp.bounds;
        screenBounds.y -= cameraY_;

        if (screenBounds.y > static_cast<float>(Config::ScreenHeight) || screenBounds.y + screenBounds.height < -30.0f)
        {
            continue;
        }

        switch (powerUp.type)
        {
        case PowerUpType::Spring:
            DrawLineEx(
                {screenBounds.x + screenBounds.width * 0.5f, screenBounds.y + screenBounds.height},
                {screenBounds.x + screenBounds.width * 0.5f, screenBounds.y + 4.0f},
                3.0f,
                {76, 174, 80, 255}
            );
            for (int loop = 0; loop < 3; ++loop)
            {
                const float y = screenBounds.y + 6.0f + (loop * 5.0f);
                DrawLineEx(
                    {screenBounds.x + 5.0f, y},
                    {screenBounds.x + screenBounds.width - 5.0f, y + 2.0f},
                    2.0f,
                    {76, 174, 80, 255}
                );
            }
            DrawRectangleRounded(
                {screenBounds.x + 2.0f, screenBounds.y + screenBounds.height - 6.0f, screenBounds.width - 4.0f, 6.0f},
                0.5f,
                4,
                {52, 122, 57, 255}
            );
            break;
        case PowerUpType::Jetpack:
            DrawRectangleRounded(screenBounds, 0.35f, 5, {214, 82, 62, 255});
            DrawRectangleRounded(
                {screenBounds.x + 4.0f, screenBounds.y + 4.0f, screenBounds.width - 8.0f, screenBounds.height - 10.0f},
                0.3f,
                4,
                {247, 178, 110, 255}
            );
            DrawTriangle(
                {screenBounds.x + screenBounds.width * 0.5f - 4.0f, screenBounds.y + screenBounds.height},
                {screenBounds.x + screenBounds.width * 0.5f + 4.0f, screenBounds.y + screenBounds.height},
                {screenBounds.x + screenBounds.width * 0.5f, screenBounds.y + screenBounds.height + 10.0f},
                {255, 167, 62, 255}
            );
            break;
        case PowerUpType::Trampoline:
            DrawRectangleRounded(
                {screenBounds.x, screenBounds.y + screenBounds.height - 8.0f, screenBounds.width, 8.0f},
                0.45f,
                4,
                {63, 81, 181, 255}
            );
            DrawLineEx(
                {screenBounds.x + 2.0f, screenBounds.y + screenBounds.height - 8.0f},
                {screenBounds.x + screenBounds.width * 0.5f, screenBounds.y + 2.0f},
                2.0f,
                {141, 159, 255, 255}
            );
            DrawLineEx(
                {screenBounds.x + screenBounds.width - 2.0f, screenBounds.y + screenBounds.height - 8.0f},
                {screenBounds.x + screenBounds.width * 0.5f, screenBounds.y + 2.0f},
                2.0f,
                {141, 159, 255, 255}
            );
            break;
        }
    }
}

void Game::DrawMonsters() const
{
    for (const Monster& monster : monsters_)
    {
        if (!monster.active)
        {
            continue;
        }

        Rectangle screenBounds = monster.bounds;
        screenBounds.y -= cameraY_;

        if (screenBounds.y > static_cast<float>(Config::ScreenHeight) || screenBounds.y + screenBounds.height < -40.0f)
        {
            continue;
        }

        DrawEllipse(
            static_cast<int>(screenBounds.x + (screenBounds.width * 0.5f)),
            static_cast<int>(screenBounds.y + (screenBounds.height * 0.55f)),
            screenBounds.width * 0.5f,
            screenBounds.height * 0.48f,
            {235, 93, 93, 255}
        );
        DrawEllipseLines(
            static_cast<int>(screenBounds.x + (screenBounds.width * 0.5f)),
            static_cast<int>(screenBounds.y + (screenBounds.height * 0.55f)),
            screenBounds.width * 0.5f,
            screenBounds.height * 0.48f,
            BLACK
        );
        DrawCircleV({screenBounds.x + 13.0f, screenBounds.y + 12.0f}, 5.0f, WHITE);
        DrawCircleV({screenBounds.x + screenBounds.width - 13.0f, screenBounds.y + 12.0f}, 5.0f, WHITE);
        DrawCircleV({screenBounds.x + 13.0f, screenBounds.y + 12.0f}, 2.0f, BLACK);
        DrawCircleV({screenBounds.x + screenBounds.width - 13.0f, screenBounds.y + 12.0f}, 2.0f, BLACK);
        DrawLineEx(
            {screenBounds.x + 10.0f, screenBounds.y + screenBounds.height - 10.0f},
            {screenBounds.x + screenBounds.width - 10.0f, screenBounds.y + screenBounds.height - 10.0f},
            2.0f,
            BLACK
        );
    }
}

void Game::DrawHud() const
{
    DrawRectangleRounded({14.0f, 12.0f, 120.0f, 46.0f}, 0.35f, 8, {255, 255, 255, 210});
    DrawRectangleLinesEx({14.0f, 12.0f, 120.0f, 46.0f}, 2.0f, BLACK);
    DrawText(TextFormat("Score %d", score_), 26, 26, 22, BLACK);

    DrawRectangleRounded({320.0f, 12.0f, 146.0f, 46.0f}, 0.35f, 8, {255, 255, 255, 210});
    DrawRectangleLinesEx({320.0f, 12.0f, 146.0f, 46.0f}, 2.0f, BLACK);
    DrawText(TextFormat("Best %d", bestScore_), 336, 26, 22, BLACK);
}

void Game::DrawMenuOverlay() const
{
    DrawRectangleRounded({34.0f, 180.0f, 412.0f, 330.0f}, 0.08f, 8, {255, 255, 255, 220});
    DrawRectangleLinesEx({34.0f, 180.0f, 412.0f, 330.0f}, 2.0f, BLACK);

    DrawText("DOODLE JUMP", 108, 220, 38, BLACK);
    DrawText("Jump forever. Fall once. Start again.", 84, 270, 22, {72, 72, 72, 255});

    DrawText("Controls", 180, 330, 28, BLACK);
    DrawText("A / Left Arrow  - move left", 110, 372, 22, BLACK);
    DrawText("D / Right Arrow - move right", 110, 404, 22, BLACK);
    DrawText("Enter or Space  - start", 110, 436, 22, BLACK);

    DrawText("Collect springs, trampolines, and jetpacks.", 72, 474, 20, {72, 72, 72, 255});
}

void Game::DrawGameOverOverlay() const
{
    DrawRectangle(0, 0, Config::ScreenWidth, Config::ScreenHeight, {0, 0, 0, 75});
    DrawRectangleRounded({72.0f, 230.0f, 336.0f, 220.0f}, 0.08f, 8, {255, 248, 234, 240});
    DrawRectangleLinesEx({72.0f, 230.0f, 336.0f, 220.0f}, 2.0f, BLACK);

    DrawText("GAME OVER", 148, 268, 38, BLACK);
    DrawText(TextFormat("Final score: %d", score_), 154, 324, 24, BLACK);
    DrawText(TextFormat("Best score: %d", bestScore_), 156, 356, 22, {62, 62, 62, 255});
    DrawText("Press Enter, Space, or R to restart", 96, 402, 20, BLACK);
}
