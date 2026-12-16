# src/app/CMakeLists.txt
# App layer. The option rules live in a small library so tests can link them;
# the pathfinder program is main.cpp on top of it.
add_library(pathfinder_cli STATIC cli.cpp)
add_library(pathfinder::cli ALIAS pathfinder_cli)
target_include_directories(pathfinder_cli PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(pathfinder_cli PUBLIC pathfinder::core)

add_executable(pathfinder main.cpp)
target_link_libraries(pathfinder PRIVATE pathfinder::cli pathfinder::io)
