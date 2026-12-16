# src/app/CMakeLists.txt
# App layer: the pathfinder command-line program. Links io (which brings core).
add_executable(pathfinder main.cpp)
target_link_libraries(pathfinder PRIVATE pathfinder::io)
