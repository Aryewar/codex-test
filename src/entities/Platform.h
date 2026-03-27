#pragma once

#include <raylib.h>

enum class PlatformType
{
    Regular,
    Moving,
    Breakable,
    Vanishing
};

struct Platform
{
    Rectangle bounds {};
    PlatformType type {PlatformType::Regular};
    float horizontalSpeed {0.0f};
    bool active {true};
    bool triggered {false};
    float timer {0.0f};
};
