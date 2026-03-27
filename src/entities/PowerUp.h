#pragma once

#include <raylib.h>

enum class PowerUpType
{
    Spring,
    Jetpack,
    Trampoline
};

struct PowerUp
{
    Rectangle bounds {};
    PowerUpType type {PowerUpType::Spring};
    bool active {true};
};
