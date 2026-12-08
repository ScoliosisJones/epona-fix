cmake_minimum_required(VERSION 3.26)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if (NOT DEFINED CMAKE_BUILD_TYPE AND NOT DEFINED ENV{CMAKE_BUILD_TYPE})
    set(CMAKE_BUILD_TYPE "RelWithDebInfo" CACHE STRING "Build type")
endif ()

project(epona_fix VERSION 1.0.0 LANGUAGES CXX)

# The Dusklight version to build against: a release tag (e.g. "v2.0.3") or a commit SHA.
# Matches the Dusklight release the Epona camera issue was reported on.
if (NOT DUSKLIGHT_VERSION)
    set(DUSKLIGHT_VERSION "v2.0.3")
endif ()
# Fetches the Dusklight sources into ./dusklight and provides DUSKLIGHT_DIR.
# Use -DDUSKLIGHT_DIR= to point at an existing Dusklight checkout.
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/FetchDusklight.cmake")
add_subdirectory("${DUSKLIGHT_DIR}/sdk" dusklight-sdk EXCLUDE_FROM_ALL)

add_mod(epona_fix
        FEATURES game
        SOURCES src/mod.cpp
        MOD_JSON mod.json
        RES_DIR res            # icon.png and banner.png for the mod manager
)

# MSVC reports __cplusplus as 199711L unless this is set. The host headers (dolphin/types.h) then
# define NULL as 0, and the standard library fails to compile (C2440 in <utility>). The game's own
# build sets these flags too, and the mod SDK's game feature does not.
if (MSVC)
    target_compile_options(epona_fix PRIVATE /Zc:__cplusplus /utf-8 /bigobj)
endif ()
