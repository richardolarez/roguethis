cmake_minimum_required(VERSION 3.20)
project(roguethis LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to a Debug build so asserts and sanitizers are on while learning.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# --- raylib: window, input, drawing, audio ---------------------------------
# FetchContent downloads and builds raylib the first time you configure, so
# there's nothing to install by hand. We use raylib only as a "platform
# layer"; the loop, math, physics and game structure are written here.
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG 5.5
  GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(raylib)

# --- the game ---------------------------------------------------------------
# CONFIGURE_DEPENDS makes CMake notice new .cpp files when you rebuild.
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(roguethis ${SOURCES})
target_include_directories(roguethis PRIVATE src)
target_link_libraries(roguethis PRIVATE raylib)

if(MSVC)
  target_compile_options(roguethis PRIVATE /W4)
else()
  target_compile_options(roguethis PRIVATE -Wall -Wextra -Wpedantic)
  # AddressSanitizer + UndefinedBehaviorSanitizer in Debug builds: they catch
  # out-of-bounds access, use-after-free and similar bugs the moment they
  # happen, instead of as a mysterious crash later.
  target_compile_options(roguethis PRIVATE $<$<CONFIG:Debug>:-fsanitize=address,undefined -fno-omit-frame-pointer>)
  target_link_options(roguethis PRIVATE $<$<CONFIG:Debug>:-fsanitize=address,undefined>)
endif()
