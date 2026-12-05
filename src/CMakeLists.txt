set(INCLUDE_COMMON "${PROJECT_SOURCE_DIR}/include/plank/common")

add_executable(application
    Application.cpp
    GameCode.cpp
)

# target_link_libraries(application
#     PRIVATE
#         plank
# )


target_include_directories(
  application
  PRIVATE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>)

target_sources(application
    PRIVATE
        ${INCLUDE_COMMON}/Game.hpp
)


target_link_libraries(application PRIVATE raylib_cpp raylib)