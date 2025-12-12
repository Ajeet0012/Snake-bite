#!/bin/bash

# Test runner script

set -e

BUILD_DIR="build"

if [ ! -d "$BUILD_DIR" ]; then
    echo "Build directory not found. Running build first..."
    ./scripts/build.sh
fi

cd $BUILD_DIR
ctest --output-on-failure

