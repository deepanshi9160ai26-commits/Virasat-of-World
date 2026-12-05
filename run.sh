#!/bin/bash
set -e
cd "$(dirname "$0")"
skm clang++ -std=c++17 dashboard.cpp -o dashboard
clang++ -std=c++17 program.cpp -o program $(pkg-config --cflags --libs raylib) -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
./dashboard
./program
./dashboard
