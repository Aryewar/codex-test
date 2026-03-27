#include "systems/WorldGenerator.h"

#include <algorithm>

#include "Config.h"

WorldGenerator::WorldGenerator()
    : random_(std::random_device {}())
{
}

void WorldGenerator::Reset(
    std::vector<Platform>& platforms,
    std::vector<PowerUp>& powerUps,
    std::vector<Monster>& monsters
)
{
    platforms.clear();
    powerUps.clear();
    monsters.clear();

    startPlatformWidth_ = Config::StartPlatformWidth;
    startPlatformX_ = (static_cast<float>(Config::ScreenWidth) - startPlatformWidth_) * 0.5f;
    startPlatformY_ = static_cast<float>(Config::ScreenHeight) - 88.0f;

    platforms.push_back({
        {startPlatformX_, startPlatformY_, startPlatformWidth_, Config::PlatformHeight},
        PlatformType::Regular
    });

    highestGeneratedY_ = startPlatformY_;

    while (highestGeneratedY_ > -Config::InitialSpawnHeight)
    {
        Platform platform = CreatePlatform(0.0f);
        platforms.push_back(platform);
        MaybeSpawnPowerUp(platform, 0.0f, powerUps);
    }
}

void WorldGenerator::Update(
    float cameraY,
    float climbedHeight,
    std::vector<Platform>& platforms,
    std::vector<PowerUp>& powerUps,
    std::vector<Monster>& monsters
)
{
    const float cleanupLine = cameraY + static_cast<float>(Config::ScreenHeight) + Config::CleanupPadding;

    std::erase_if(platforms, [cleanupLine](const Platform& platform) {
        return !platform.active || platform.bounds.y > cleanupLine;
    });
    std::erase_if(powerUps, [cleanupLine](const PowerUp& powerUp) {
        return !powerUp.active || powerUp.bounds.y > cleanupLine;
    });
    std::erase_if(monsters, [cleanupLine](const Monster& monster) {
        return !monster.active || monster.bounds.y > cleanupLine;
    });

    while (highestGeneratedY_ > cameraY - Config::SpawnBufferAbove)
    {
        Platform platform = CreatePlatform(climbedHeight);
        platforms.push_back(platform);
        MaybeSpawnPowerUp(platform, climbedHeight, powerUps);
        MaybeSpawnMonster(platform, climbedHeight, monsters);
    }
}

float WorldGenerator::GetStartPlatformX() const
{
    return startPlatformX_;
}

float WorldGenerator::GetStartPlatformY() const
{
    return startPlatformY_;
}

float WorldGenerator::GetStartPlatformWidth() const
{
    return startPlatformWidth_;
}

Platform WorldGenerator::CreatePlatform(float climbedHeight)
{
    const float difficulty = std::clamp(climbedHeight / 2400.0f, 0.0f, 1.2f);
    const float spacingMin = Config::PlatformSpacingMin + (difficulty * 14.0f);
    const float spacingMax = Config::PlatformSpacingMax + (difficulty * 28.0f);
    highestGeneratedY_ -= RandomFloat(spacingMin, spacingMax);

    const PlatformType type = ChoosePlatformType(climbedHeight);

    float width = Config::PlatformWidth;
    if (type == PlatformType::Breakable)
    {
        width -= 12.0f;
    }
    else if (type == PlatformType::Vanishing)
    {
        width -= 8.0f;
    }

    const float x = RandomFloat(18.0f, static_cast<float>(Config::ScreenWidth) - width - 18.0f);

    Platform platform;
    platform.bounds = {x, highestGeneratedY_, width, Config::PlatformHeight};
    platform.type = type;

    if (type == PlatformType::Moving)
    {
        const float direction = Roll(0.5f) ? 1.0f : -1.0f;
        platform.horizontalSpeed = RandomFloat(Config::MovingPlatformSpeedMin, Config::MovingPlatformSpeedMax) * direction;
    }

    return platform;
}

void WorldGenerator::MaybeSpawnPowerUp(
    const Platform& platform,
    float climbedHeight,
    std::vector<PowerUp>& powerUps
)
{
    if (platform.type == PlatformType::Breakable || platform.type == PlatformType::Vanishing)
    {
        return;
    }

    const float difficulty = std::clamp(climbedHeight / 2200.0f, 0.0f, 1.0f);
    if (!Roll(0.10f + (difficulty * 0.08f)))
    {
        return;
    }

    PowerUpType type = PowerUpType::Spring;
    const float choice = RandomFloat(0.0f, 1.0f);
    if (climbedHeight > 900.0f && choice > 0.82f)
    {
        type = PowerUpType::Jetpack;
    }
    else if (choice > 0.45f)
    {
        type = PowerUpType::Trampoline;
    }

    powerUps.push_back({
        {
            platform.bounds.x + (platform.bounds.width * 0.5f) - (Config::PowerUpSize * 0.5f),
            platform.bounds.y - Config::PowerUpSize - 4.0f,
            Config::PowerUpSize,
            Config::PowerUpSize
        },
        type
    });
}

void WorldGenerator::MaybeSpawnMonster(
    const Platform& platform,
    float climbedHeight,
    std::vector<Monster>& monsters
)
{
    if (climbedHeight < 700.0f || platform.type == PlatformType::Breakable)
    {
        return;
    }

    const float difficulty = std::clamp(climbedHeight / 2600.0f, 0.0f, 1.0f);
    if (!Roll(0.04f + (difficulty * 0.08f)))
    {
        return;
    }

    const float x = std::clamp(
        platform.bounds.x + (platform.bounds.width * 0.5f) - (Config::MonsterWidth * 0.5f),
        18.0f,
        static_cast<float>(Config::ScreenWidth) - Config::MonsterWidth - 18.0f
    );
    const float direction = Roll(0.5f) ? 1.0f : -1.0f;

    monsters.push_back({
        {x, platform.bounds.y - Config::MonsterHeight - 12.0f, Config::MonsterWidth, Config::MonsterHeight},
        RandomFloat(Config::MonsterSpeedMin, Config::MonsterSpeedMax) * direction
    });
}

PlatformType WorldGenerator::ChoosePlatformType(float climbedHeight)
{
    const float difficulty = std::clamp(climbedHeight / 2500.0f, 0.0f, 1.0f);
    const float regularChance = 0.72f - (difficulty * 0.18f);
    const float movingChance = 0.15f + (difficulty * 0.13f);
    const float breakableChance = 0.08f + (difficulty * 0.06f);

    const float roll = RandomFloat(0.0f, 1.0f);
    if (roll < regularChance)
    {
        return PlatformType::Regular;
    }
    if (roll < regularChance + movingChance)
    {
        return PlatformType::Moving;
    }
    if (roll < regularChance + movingChance + breakableChance)
    {
        return PlatformType::Breakable;
    }
    return PlatformType::Vanishing;
}

float WorldGenerator::RandomFloat(float minimum, float maximum)
{
    std::uniform_real_distribution<float> distribution(minimum, maximum);
    return distribution(random_);
}

bool WorldGenerator::Roll(float chance)
{
    return RandomFloat(0.0f, 1.0f) < chance;
}
