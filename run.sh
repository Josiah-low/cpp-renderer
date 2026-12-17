#!/usr/bin/env bash
set -e
cmake --preset debug
cmake --build --preset debug
./build/debug/rasterizer