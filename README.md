# Awesome winter road thingy
This is the main code repository for the P1 project of group `cs-26-dat-1-08`.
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
Build first, then run `ctest`
