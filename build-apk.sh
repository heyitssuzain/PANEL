#!/bin/bash

# Simple script to build the Free Fire Headshot Panel APK
echo "Building Free Fire Advanced Anti-Ban Headshot Panel..."

# Check if gradlew exists
if [ ! -f "./gradlew" ]; then
    echo "Error: gradlew file not found!"
    exit 1
fi

# Make gradlew executable
chmod +x ./gradlew

# Build the release APK
echo "Building release APK..."
./gradlew assembleRelease

# Check if build was successful
if [ $? -eq 0 ]; then
    echo "Build successful!"
    echo "APK is located at: app/build/outputs/apk/release/app-release-unsigned.apk"
else
    echo "Build failed!"
    exit 1
fi

echo "Build process completed."