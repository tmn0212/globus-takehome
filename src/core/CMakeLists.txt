# src/core/CMakeLists.txt
# Core layer: pure logic. Links nothing, so JSON or I/O code cannot creep in.
add_library(pathfinder_core STATIC
  grid.cpp
  bfs.cpp)
add_library(pathfinder::core ALIAS pathfinder_core)
target_include_directories(pathfinder_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
