#!/bin/bash

# Quick check script for Aurora source files

echo "Checking Aurora source files..."

# Count source files
source_count=$(find src -name "*.cpp" | wc -l)
header_count=$(find include -name "*.h" | wc -l)

echo "Found $source_count source files in src/"
echo "Found $header_count header files in include/"

# Check for critical files
critical_files=(
    "src/api.cpp"
    "include/api.h"
    "src/jni_bridge.cpp"
    "app/src/main/java/com/antiban/freefire/Aurora.java"
)

echo ""
echo "Checking critical files:"
for file in "${critical_files[@]}"; do
    if [ -f "$file" ]; then
        echo "✓ $file"
    else
        echo "✗ $file"
    fi
done

# Show basic structure
echo ""
echo "Project structure:"
find . -maxdepth 2 -type d | grep -v "\.git" | sort
echo ""

echo "Check completed successfully!"