#pragma once

#include <random>
#include <vector>

#include "entities/Monster.h"
#include "entities/Platform.h"
#include "entities/PowerUp.h"

class WorldGenerator
{
public:
    WorldGenerator();

    void Reset(
        std::vector<Platform>& platforms,
        std::vector<PowerUp>& powerUps,
        std::vector<Monster>& monsters
    );
    void Update(
        float cameraY,
        float climbedHeight,
        std::vector<Platform>& platforms,
        std::vector<PowerUp>& powerUps,
        std::vector<Monster>& monsters
    );

    [[nodiscard]] float GetStartPlatformX() const;
    [[nodiscard]] float GetStartPlatformY() const;
    [[nodiscard]] float GetStartPlatformWidth() const;

private:
    Platform CreatePlatform(float climbedHeight);
    void MaybeSpawnPowerUp(const Platform& platform, float climbedHeight, std::vector<PowerUp>& powerUps);
    void MaybeSpawnMonster(const Platform& platform, float climbedHeight, std::vector<Monster>& monsters);
    PlatformType ChoosePlatformType(float climbedHeight);
    float RandomFloat(float minimum, float maximum);
    bool Roll(float chance);

    std::mt19937 random_;
    float highestGeneratedY_ {0.0f};
    float startPlatformX_ {0.0f};
    float startPlatformY_ {0.0f};
    float startPlatformWidth_ {0.0f};
};
