#pragma once

#include <limits>
#include <optional>
#include <vector>

#include <raylib.h>

#include "Config.h"
#include "entities/Monster.h"
#include "entities/Platform.h"
#include "entities/Player.h"
#include "entities/PowerUp.h"

namespace CollisionSystem
{
struct LandingResult
{
    bool landed {false};
    PlatformType platformType {PlatformType::Regular};
};

inline LandingResult HandlePlatformLanding(Player& player, std::vector<Platform>& platforms)
{
    if (!player.IsFalling())
    {
        return {};
    }

    const Rectangle playerBounds = player.GetBounds();
    const float previousBottom = player.GetPreviousBottom();
    const float currentBottom = player.GetBottom();

    int bestIndex = -1;
    float bestTop = std::numeric_limits<float>::max();

    for (size_t index = 0; index < platforms.size(); ++index)
    {
        const Platform& platform = platforms[index];
        if (!platform.active)
        {
            continue;
        }

        const bool overlapsX =
            playerBounds.x + playerBounds.width > platform.bounds.x + 8.0f &&
            playerBounds.x < platform.bounds.x + platform.bounds.width - 8.0f;
        const bool crossedTop = previousBottom <= platform.bounds.y + 6.0f && currentBottom >= platform.bounds.y;

        if (overlapsX && crossedTop && platform.bounds.y < bestTop)
        {
            bestIndex = static_cast<int>(index);
            bestTop = platform.bounds.y;
        }
    }

    if (bestIndex < 0)
    {
        return {};
    }

    Platform& platform = platforms[bestIndex];
    player.SnapToTop(platform.bounds.y);
    player.Bounce(Config::NormalJumpSpeed);

    if (platform.type == PlatformType::Breakable)
    {
        platform.active = false;
    }
    else if (platform.type == PlatformType::Vanishing)
    {
        platform.triggered = true;
        platform.timer = 0.18f;
    }

    return {true, platform.type};
}

inline std::optional<PowerUpType> CollectPowerUp(Player& player, std::vector<PowerUp>& powerUps)
{
    const Rectangle playerBounds = player.GetBounds();

    for (PowerUp& powerUp : powerUps)
    {
        if (!powerUp.active)
        {
            continue;
        }

        if (CheckCollisionRecs(playerBounds, powerUp.bounds))
        {
            powerUp.active = false;
            return powerUp.type;
        }
    }

    return std::nullopt;
}

inline bool CheckMonsterHit(const Player& player, const std::vector<Monster>& monsters)
{
    const Rectangle playerBounds = player.GetBounds();

    for (const Monster& monster : monsters)
    {
        if (monster.active && CheckCollisionRecs(playerBounds, monster.bounds))
        {
            return true;
        }
    }

    return false;
}
}
