#pragma once

namespace Config
{
constexpr int ScreenWidth = 480;
constexpr int ScreenHeight = 800;
constexpr int TargetFps = 144;

constexpr float CameraFollowLine = ScreenHeight * 0.34f;
constexpr float SpawnBufferAbove = 720.0f;
constexpr float InitialSpawnHeight = 2200.0f;
constexpr float CleanupPadding = 200.0f;

constexpr float PlayerWidth = 46.0f;
constexpr float PlayerHeight = 46.0f;
constexpr float PlayerMoveSpeed = 320.0f;
constexpr float Gravity = 1700.0f;
constexpr float NormalJumpSpeed = -920.0f;
constexpr float SpringJumpSpeed = -1220.0f;
constexpr float TrampolineJumpSpeed = -1450.0f;
constexpr float JetpackLiftSpeed = -1150.0f;
constexpr float JetpackDuration = 0.85f;

constexpr float StartPlatformWidth = 120.0f;
constexpr float PlatformWidth = 88.0f;
constexpr float PlatformHeight = 18.0f;
constexpr float PlatformSpacingMin = 78.0f;
constexpr float PlatformSpacingMax = 118.0f;
constexpr float MovingPlatformSpeedMin = 70.0f;
constexpr float MovingPlatformSpeedMax = 120.0f;

constexpr float PowerUpSize = 24.0f;
constexpr float MonsterWidth = 42.0f;
constexpr float MonsterHeight = 34.0f;
constexpr float MonsterSpeedMin = 45.0f;
constexpr float MonsterSpeedMax = 80.0f;

constexpr float ScorePixelsPerPoint = 10.0f;
constexpr float OffscreenDeathPadding = 80.0f;
}
