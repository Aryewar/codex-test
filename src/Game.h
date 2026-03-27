#pragma once

#include <vector>

#include "core/GameState.h"
#include "entities/Monster.h"
#include "entities/Platform.h"
#include "entities/Player.h"
#include "entities/PowerUp.h"
#include "systems/WorldGenerator.h"

class Game
{
public:
    Game();

    void Update(float deltaTime);
    void Draw() const;
    void StartSmokeTestRun();

private:
    void ResetRun();
    void BeginRun();
    void FinishRun();
    void UpdatePlaying(float deltaTime);
    void UpdatePlatforms(float deltaTime);
    void UpdateMonsters(float deltaTime);
    void UpdateCamera();
    void ApplyPowerUp(PowerUpType powerUpType);

    [[nodiscard]] float GetClimbedHeight() const;
    [[nodiscard]] int CalculateScore() const;

    void DrawBackground() const;
    void DrawPlatforms() const;
    void DrawPowerUps() const;
    void DrawMonsters() const;
    void DrawHud() const;
    void DrawMenuOverlay() const;
    void DrawGameOverOverlay() const;

    GameState state_ {GameState::Menu};
    Player player_;
    WorldGenerator worldGenerator_;
    std::vector<Platform> platforms_;
    std::vector<PowerUp> powerUps_;
    std::vector<Monster> monsters_;
    float cameraY_ {0.0f};
    float startPlayerY_ {0.0f};
    float highestPointY_ {0.0f};
    int score_ {0};
    int bestScore_ {0};
};
