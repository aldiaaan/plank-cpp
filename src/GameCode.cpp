#include <filesystem>
#include <optional>
#include <print>
#include <system_error>
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER

#include "GameCode.hpp"

#include <windows.h>

namespace fs = std::filesystem;

bool DestroyCodeDll(const GameCode* code) {
    std::println("destroying {}", code->DllName);
    if (FreeLibrary(static_cast<HMODULE>(code->DllHandle))) {
        return true;
    }
    return false;
}

std::optional<std::string> CheckForNewDll(fs::path root,
                                          std::string currentDllName) {

    std::error_code ec;

    if (currentDllName == "plank.ping.dll") {
        if (fs::exists(root / "plank.dll", ec)) {
            std::error_code ec;
            fs::rename(root / "plank.dll", root / "plank.pong.dll", ec);

            if (ec) {
                std::println("failed to swtich to pong.dll");
            }
            return "plank.pong.dll";
        }
    }

    if (currentDllName == "plank.pong.dll") {
        if (fs::exists(root / "plank.dll", ec)) {
            std::error_code ec;
            fs::rename(root / "plank.dll", root / "plank.ping.dll", ec);

            if (ec) {
                std::println("failed to swtich to ping.dll: {}", ec.message());
            }
            return "plank.ping.dll";
        }
    }

    return std::nullopt;
}; // namespace std::filesystem

bool LoadGameCode(std::string dllName, GameCode& code) {
    auto dll = LoadLibraryA(dllName.c_str());

    if (!dll) {
        auto err = GetLastError();
        return false;
    }

    auto initialize = reinterpret_cast<PlankInitializeFn>(
        GetProcAddress(dll, "PlankInitialize"));
    auto draw = reinterpret_cast<PlankDrawFn>(GetProcAddress(dll, "PlankDraw"));
    auto update =
        reinterpret_cast<PlankUpdateFn>(GetProcAddress(dll, "PlankUpdate"));

    code.DrawFn = draw;
    code.InitializeFn = initialize;
    code.UpdateFn = update;

    if (!initialize || !draw || !update) {
        return false;
    }

    code.DllName = dllName;
    code.DllHandle = dll;

    return true;
}