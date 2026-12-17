#!/bin/bash
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -O3 -ffast-math -march=native -pthread clay.cpp -o render
if [ -f sound.cpp ]; then clang++ -std=c++20 -O2 sound.cpp -o sound; fi
