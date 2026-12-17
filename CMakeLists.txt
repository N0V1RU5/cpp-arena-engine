cmake_minimum_required(VERSION 3.11) # FetchContent is available in 3.11+
project(arena_engine)

# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)

# Dependencies
set(RAYLIB_VERSION 6.0)
find_package(raylib ${RAYLIB_VERSION} QUIET) # QUIET or REQUIRED
if (NOT raylib_FOUND) # If there's none, fetch and build raylib
  include(FetchContent)
  FetchContent_Declare(
    raylib
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
  )
  FetchContent_GetProperties(raylib)
  if (NOT raylib_POPULATED) # Have we downloaded raylib yet?
    set(FETCHCONTENT_QUIET NO)
    FetchContent_MakeAvailable(raylib)
  endif()
endif()

# Our Project

add_library(arena_core arena.cpp)

add_executable(arena_bench bench.cpp)
target_link_libraries(arena_bench arena_core)

add_executable(arena_viz main.cpp)
target_link_libraries(arena_viz arena_core raylib)


# testing
add_executable(arena_test test.cpp)
target_link_libraries(arena_test arena_core)
