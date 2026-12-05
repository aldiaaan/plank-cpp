#include "GameCode.hpp"
#include "raylib.h"

#include <filesystem>
#include <plank/common/Game.hpp>
#include <print>
#include <raylib-cpp.hpp>

namespace fs = std::filesystem;

int main() {

    std::println("Hello application");

    GameCode code{};
    GameState state{};

    double lastTimeChecked{};

    std::error_code ec;

    const fs::path dir = GetApplicationDirectory();
    fs::rename(dir / "plank.dll", dir / "plank.ping.dll", ec);

    if (ec) {
        std::println("rename failed: {}", ec.message());
        return 1;
    }

    auto result = LoadGameCode("plank.ping.dll", code);

    if (!result) {
        std::println("Failed to load game code!");
        return 1;
    }

    code.InitializeFn();

    raylib::InitWindow(1366, 768, "Example");

    SetTargetFPS(120);

    std::string currentDllName = code.DllName;
    std::string lastDllName = code.DllName;
    bool shouldReload = false;

    while (!WindowShouldClose()) {

        if (shouldReload) {
            DestroyCodeDll(&code);
            LoadGameCode(currentDllName, code);
            code.InitializeFn();
            shouldReload = false;
        }

        if (lastTimeChecked + GetFrameTime() > 0.05) {
            auto result =
                CheckForNewDll(GetApplicationDirectory(), currentDllName);
            if (result) {
                shouldReload = true;
                lastDllName = currentDllName;
                currentDllName = result.value();
                std::println("dll switched to {}", currentDllName);
                lastTimeChecked = 0;
            } else {
            }
            // check every 2 seconds for new dll
        }
        state.TimeElapsed += GetFrameTime();
        state.DeltaTime = GetFrameTime();
        lastTimeChecked += state.DeltaTime;
        code.UpdateFn(state.DeltaTime);
        BeginDrawing();
        code.DrawFn();
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
