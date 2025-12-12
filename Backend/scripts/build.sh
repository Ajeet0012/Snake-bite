#!/bin/bash

# Build script for Snake Game Backend

set -e

BUILD_TYPE=${1:-Release}
BUILD_DIR="build"

echo "Building Snake Game Backend in $BUILD_TYPE mode..."

mkdir -p $BUILD_DIR
cd $BUILD_DIR

cmake .. -DCMAKE_BUILD_TYPE=$BUILD_TYPE
cmake --build . -j$(nproc)

echo "Build complete!"

