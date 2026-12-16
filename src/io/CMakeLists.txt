# src/io/CMakeLists.txt
# IO layer: reads map files. Uses core publicly and JSON privately, so code
# that links pathfinder::io never sees the JSON library.
add_library(pathfinder_io STATIC
  map_loader.cpp
  render.cpp)
add_library(pathfinder::io ALIAS pathfinder_io)
target_include_directories(pathfinder_io PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(pathfinder_io
  PUBLIC pathfinder::core
  PRIVATE nlohmann_json::nlohmann_json)
