# CMakeLists.txt (top level)
# Builds the pathfinder library layers, the command-line program and the tests.
cmake_minimum_required(VERSION 3.21)
project(pathfinder LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)

# Third-party: nlohmann/json v3.12.0 (MIT), fetched at configure time and
# pinned by hash so the build is reproducible.
include(FetchContent)
FetchContent_Declare(json
  URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
  URL_HASH SHA256=42f6e95cad6ec532fd372391373363b62a14af6d771056dbfc86160e6dfff7aa
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(json)

# Layers, lowest first. Each layer may only depend on the ones above it here.
add_subdirectory(src/core)   # pathfinder::core  grid + search, no dependencies
add_subdirectory(src/io)    # pathfinder::io    map files; the only user of JSON

# The program, tests and example are only built when this is the top-level
# project. A game that adds this repo with add_subdirectory() gets just the
# pathfinder::core and pathfinder::io libraries.
if(PROJECT_IS_TOP_LEVEL)
  add_subdirectory(src/app)  # pathfinder        command-line program
  enable_testing()
  add_subdirectory(tests)
  add_executable(example_library_usage examples/library_usage.cpp)
  target_link_libraries(example_library_usage PRIVATE pathfinder::io)
  target_compile_definitions(example_library_usage PRIVATE
    EXAMPLE_MAP="${PROJECT_SOURCE_DIR}/samples/open_field.json")
  add_test(NAME example_library_usage COMMAND example_library_usage)
endif()
