# tests/CMakeLists.txt
# Registers every unit test with CTest.

# add_unit_test(<name> <source> <libs...>): one executable per unit, run by CTest.
function(add_unit_test name source)
  add_executable(${name} ${source})
  target_link_libraries(${name} PRIVATE ${ARGN})
  add_test(NAME ${name} COMMAND ${name})
endfunction()

add_unit_test(test_grid core/test_grid.cpp pathfinder::core)
add_unit_test(test_bfs  core/test_bfs.cpp  pathfinder::core)

# IO tests build their input maps with nlohmann/json, and read the sample file.
add_unit_test(test_map_loader io/test_map_loader.cpp pathfinder::io nlohmann_json::nlohmann_json)
target_compile_definitions(test_map_loader PRIVATE SAMPLE_DIR="${PROJECT_SOURCE_DIR}/samples")
add_unit_test(test_render io/test_render.cpp pathfinder::io)

# App tests: the command-line rules.
add_unit_test(test_cli app/test_cli.cpp pathfinder::cli)
