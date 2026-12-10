# Awesome winter road thingy
This is the main code repository for the P1 project of group `cs-26-dat-1-08`.
# Dependencies
We depend on `libxml2` and `raylib`. For ubuntu, this means installing the following:
```
  sudo apt install build-essential git \
  libxml2 \
  libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
```
# Building
```
mkdir build
cd build
cmake ..
make
```
Additionally, there exists also a custom `CMAKE_BUILD_TYPE` called `CUSTOMDEBUG` that have extra compilation flags. Check `/CMakeLists.txt` for the specific flags.
```
CMAKE_BUILD_TYPE=CUSTOMDEBUG cmake ..
make
```

## Unit testing
Build first, then run `ctest`.
Building and unit testing can also be done as a one-liner:
```
  cmake .. && make && ctest
```
Or with additional compilation flags:
```
  CMAKE_BUILD_TYPE=CUSTOMDEBUG cmake .. && make && ctest --output-on-failure
```
