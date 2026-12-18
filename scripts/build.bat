@echo off
REM Build script for Aurora anti-ban panel

echo Building Aurora anti-ban panel...

REM Create build directory if it doesn't exist
if not exist build mkdir build

REM Configure CMake
cmake -B build ^
    -DCMAKE_BUILD_TYPE=Release ^
    -DCMAKE_TOOLCHAIN_FILE=%ANDROID_NDK_HOME%\build\cmake\android.toolchain.cmake ^
    -DANDROID_ABI=arm64-v8a ^
    -DANDROID_PLATFORM=android-24 ^
    -DCMAKE_CXX_FLAGS="-O2 -fvisibility=hidden -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti"

REM Build the project
cmake --build build --config Release

echo Build completed successfully!