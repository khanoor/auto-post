#!/bin/bash
set -eu
cd "$(dirname "$0")"
clang++ -std=c++20 -O3 -ffast-math -march=native -pthread scene.cpp -o render
clang++ -std=c++20 -O2 sound.cpp -o sound
