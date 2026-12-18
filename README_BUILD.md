# Building Aurora

This project uses CMake and the Android NDK for building.

## Prerequisites

- Android NDK (r21 or later)
- CMake 3.4 or later
- A working C++17 compiler for ARM64

## Build Process

### Using Windows

1. Ensure `ANDROID_NDK_HOME` environment variable is set to your Android NDK directory
2. Run the build script:
   ```
   scripts\build.bat
   ```

3. Package the final APK:
   ```
   scripts\pack.bat
   ```

### Using Linux/macOS

1. Ensure `ANDROID_NDK_HOME` environment variable is set to your Android NDK directory
2. Make the scripts executable:
   ```bash
   chmod +x scripts/build.sh scripts/pack.sh
   ```

3. Run the build script:
   ```bash
   ./scripts/build.sh
   ```

4. Package the final APK:
   ```bash
   ./scripts/pack.sh
   ```

## Output

The build process will generate:
- `lib/arm64-v8a/libaurora-core.so` - The main native library

## Build Configuration

The build uses:
- ARM64 architecture (`arm64-v8a`)
- Android API level 24 (`android-24`)
- C++17 standard
- Optimized release build (`-O2`)
- No exceptions or RTTI (`-fno-exceptions -fno-rtti`)
- Hidden symbol visibility (`-fvisibility=hidden`)