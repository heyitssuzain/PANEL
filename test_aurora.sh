#!/bin/bash

# Test script for Aurora anti-ban panel

echo "Testing Aurora anti-ban panel functionality..."

# Check if we have the required tools
if ! command -v cmake &> /dev/null; then
    echo "Error: CMake is required but not installed"
    exit 1
fi

if [ -z "$ANDROID_NDK_HOME" ]; then
    echo "Error: ANDROID_NDK_HOME environment variable is not set"
    exit 1
fi

echo "Building Aurora..."
./scripts/build.sh

if [ $? -eq 0 ]; then
    echo "Build successful!"
    
    echo "Packing Aurora..."
    ./scripts/pack.sh
    
    if [ $? -eq 0 ]; then
        echo "Packaging successful!"
        echo "Final library created: lib/arm64-v8a/libaurora-core.so"
        
        # Show file size
        ls -la lib/arm64-v8a/libaurora-core.so
        
        echo ""
        echo "Aurora anti-ban panel is ready for use!"
        echo "To install on Android device:"
        echo "1. Install the APK"
        echo "2. Launch Free Fire through the panel"
        echo "3. Toggle aim assist on/off as needed"
    else
        echo "Packaging failed!"
        exit 1
    fi
else
    echo "Build failed!"
    exit 1
fi

echo ""
echo "Test completed."