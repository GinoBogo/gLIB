#!/usr/bin/env bash
# @file clean.sh
#
# @brief Clean CMake build artifacts.
#
# @date March, 2025
# @author Gino Francesco Bogo
# @copyright Copyright (c) 2025 Gino Francesco Bogo. MIT License.
# @version 1.0.0

set -euo pipefail

clear

if [ -d "build" ]; then
    cmake --build ./build --target clean
fi

echo '... Done!'

# -----------------------------------------------------------------------------
# End of File
