#ifndef PLANK_COMMON_GAME_HPP
#define PLANK_COMMON_GAME_HPP

#ifdef PLANK_BUILDING_GAME
#define PLANK_API extern "C" __declspec(dllexport)
#else
#define PLANK_API extern "C"
#endif

struct GameState {
    double TimeElapsed;
    float DeltaTime;
};

#endif // PLANK_COMMON_GAME_HPP
