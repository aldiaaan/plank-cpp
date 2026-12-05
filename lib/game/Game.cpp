#include "plank/common/Game.hpp"

#include "raylib.h"

#include <print>

PLANK_API void PlankUpdate(float dt) {}

PLANK_API void PlankDraw() {
    ClearBackground(RED);
    DrawText("Congratulation!!", 190, 200, 90, LIGHTGRAY);
    DrawText("asdasd!! SICKKKK", 190, 400, 90, LIGHTGRAY);
}

PLANK_API void PlankInitialize() { std::println("Plank init"); }

PLANK_API void PlankQuit() {}