# This file downloads mtest to the project.
# To use it, just include the file in the top level CMakeLists.txt file, e.g.:
#   include(cmake/mtest.cmake)

# Setting this policy to NEW avoids a warning in newer versions of CMake.
cmake_policy(SET CMP0135 NEW)

# Installation of a testing framework - here the simple mtest.
include(FetchContent)
FetchContent_Declare(raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.zip
        URL_HASH SHA256=7a0bc2d6ad385f244fac2947f9584520b654fb4fb7d6575856247f323cecb63a
)
FetchContent_MakeAvailable(raylib)
