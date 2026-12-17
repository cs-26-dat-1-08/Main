# Setting this policy to NEW avoids a warning in newer versions of CMake.
cmake_policy(SET CMP0135 NEW)

include(FetchContent)
FetchContent_Declare(raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.zip
        URL_HASH SHA256=7a0bc2d6ad385f244fac2947f9584520b654fb4fb7d6575856247f323cecb63a
)
FetchContent_MakeAvailable(raylib)
