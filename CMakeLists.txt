cmake_minimum_required(VERSION 3.4)
project(aurora)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Android NDK settings
set(ANDROID_PLATFORM android-24)
set(ANDROID_ABI arm64-v8a)

# Compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2 -fvisibility=hidden -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti")

# Source files
set(SOURCES
    src/proc_scan.cpp
    src/ptrace_attach.cpp
    src/elf_maps.cpp
    src/metadata.cpp
    src/il2cpp_resolve.cpp
    src/patch_engine.cpp
    src/verify.cpp
    src/api.cpp
    src/jni_bridge.cpp
)

# Include directories
include_directories(
    include
    third_party
)

# Create shared library
add_library(aurora-core SHARED ${SOURCES})

# Link libraries
target_link_libraries(aurora-core log)