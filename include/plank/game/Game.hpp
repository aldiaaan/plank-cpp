#ifndef PLANK_GAME_GAME_HPP
#define PLANK_GAME_GAME_HPP

#include <plank/common/Game.hpp>

namespace plank {
namespace game {

PLANK_API void PlankUpdate(float dt);
PLANK_API void PlankDraw();
PLANK_API void PlankInitialize();
PLANK_API void PlankQuit();

} // namespace game
} // namespace plank

#endif // PLANK_GAME_GAME_HPP
