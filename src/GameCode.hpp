#ifndef PLANK_GAME_CODE_HPP
#define PLANK_GAME_CODE_HPP

#include <filesystem>
#include <optional>
#include <string>

using PlankInitializeFn = void (*)();
using PlankUpdateFn = void (*)(float dt);
using PlankDrawFn = void (*)();

struct GameCode {
    PlankInitializeFn InitializeFn;
    PlankUpdateFn UpdateFn;
    PlankDrawFn DrawFn;
    void* DllHandle;
    std::string DllName;
};

std::optional<std::string> CheckForNewDll(std::filesystem::path root,
                                          std::string currentDllName);
bool LoadGameCode(std::string dllName, GameCode& code);
bool DestroyCodeDll(const GameCode* code);

#endif // PLANK_GAME_CODE_HPP
