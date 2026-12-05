add_library(plank MODULE "")

# add_library(plank::plank ALIAS plank)

target_include_directories(
  plank
  PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>)

set_target_properties(plank PROPERTIES LINKER_LANGUAGE CXX)

add_subdirectory(math)
add_subdirectory(game)
# add_subdirectory(Graphics)
