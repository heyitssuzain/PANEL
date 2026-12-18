#!/bin/bash

# Pack script for Aurora anti-ban panel

set -e

echo "Packing Aurora anti-ban panel..."

# First build the project
./scripts/build.sh

# Create necessary directories
mkdir -p lib/arm64-v8a

# Copy the built library
cp build/libaurora-core.so lib/arm64-v8a/libaurora-core.so

# Strip the library to reduce size
strip --strip-all lib/arm64-v8a/libaurora-core.so

echo "Packing completed successfully!"
echo "Generated: lib/arm64-v8a/libaurora-core.so"