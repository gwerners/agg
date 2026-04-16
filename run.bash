#!/bin/bash
set -e
cd "$(dirname "$0")"

BUILD_DIR="build/linux-debug/work"

# Build if needed
if [ ! -d "$BUILD_DIR" ]; then
    echo "Building first..."
    ./build.bash
fi

cd "$BUILD_DIR"
if [ -n "$1" ]; then
    ./"$1"
else
    ./launcher
fi
