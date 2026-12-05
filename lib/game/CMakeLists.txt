set(INCLUDE_ROOT "${PROJECT_SOURCE_DIR}/include/plank/game")
set(INCLUDE_COMMON "${PROJECT_SOURCE_DIR}/include/plank/common")

target_compile_definitions(plank PRIVATE PLANK_BUILDING_GAME)

target_sources(plank
    PRIVATE
        ${INCLUDE_ROOT}/Game.hpp
        ${INCLUDE_COMMON}/Game.hpp
        Game.cpp
)

target_link_libraries(plank PRIVATE raylib_cpp raylib)