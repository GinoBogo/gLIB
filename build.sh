#!/usr/bin/env bash
# @file build.sh
#
# @brief Configure and build the project with CMake.
#
# @date March, 2025
# @author Gino Francesco Bogo
# @copyright Copyright (c) 2025 Gino Francesco Bogo. MIT License.
# @version 1.0.0

set -euo pipefail

clear

BUILD_TYPE=${1:-Release}

echo "Build type: $BUILD_TYPE"

if [ ! -d "build" ]; then
    mkdir build
fi

cd ./build

cmake "../CMakeLists.txt" -B ./ -DCMAKE_BUILD_TYPE=$BUILD_TYPE -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

cmake --build ./ --config $BUILD_TYPE

# Only copy compile_commands.json if it doesn't exist in parent directory or is different
if [ -f "compile_commands.json" ]; then
    if [ ! -f "../compile_commands.json" ] || ! cmp -s "compile_commands.json" "../compile_commands.json"; then
        cp "compile_commands.json" "../"
    fi
fi

echo '... Done!'

# -----------------------------------------------------------------------------
# End of File
