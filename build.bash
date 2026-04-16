#!/bin/bash
set -e
cd "$(dirname "$0")"
cmake --preset linux-debug
cmake --build --preset linux-debug -j$(nproc)
