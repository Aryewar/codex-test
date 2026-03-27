#pragma once

#include <raylib.h>

struct Monster
{
    Rectangle bounds {};
    float horizontalSpeed {0.0f};
    bool active {true};
};
