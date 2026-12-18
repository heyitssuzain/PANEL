@echo off
REM Pack script for Aurora anti-ban panel

echo Packing Aurora anti-ban panel...

REM First build the project
call scripts\build.bat

REM Create necessary directories
if not exist lib mkdir lib
if not exist lib\arm64-v8a mkdir lib\arm64-v8a

REM Copy the built library
copy build\libaurora-core.so lib\arm64-v8a\libaurora-core.so

echo Packing completed successfully!
echo Generated: lib\arm64-v8a\libaurora-core.so