#include <algorithm>
#include <string_view>

#include <raylib.h>

#include "Config.h"
#include "Game.h"

int main(int argc, char* argv[])
{
    const bool smokeTest = argc > 1 && std::string_view(argv[1]) == "--smoke-test";

    if (smokeTest)
    {
        SetConfigFlags(FLAG_WINDOW_HIDDEN);
    }

    InitWindow(Config::ScreenWidth, Config::ScreenHeight, "Doodle Jump Clone");
    SetTargetFPS(Config::TargetFps);

    Game game;

    if (smokeTest)
    {
        game.StartSmokeTestRun();
        for (int frame = 0; frame < 3; ++frame)
        {
            BeginDrawing();
            game.Update(1.0f / 60.0f);
            game.Draw();
            EndDrawing();
        }

        CloseWindow();
        return 0;
    }

    while (!WindowShouldClose())
    {
        const float deltaTime = std::min(GetFrameTime(), 1.0f / 30.0f);

        BeginDrawing();
        game.Update(deltaTime);
        game.Draw();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
