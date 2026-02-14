#!/bin/bash
# Build script for Thread Pool project on Linux/Mac

echo "=== Thread Pool Build Script ==="
echo ""

# Check for g++
if command -v g++ &> /dev/null; then
    echo "Found g++ compiler"
    echo "Compiling..."
    g++ -std=c++17 -pthread -O2 -Wall -Wextra main.cpp -o threadpool
    
    if [ $? -eq 0 ]; then
        echo ""
        echo "Build successful! Running program..."
        echo ""
        ./threadpool
    else
        echo "Build failed!"
        exit 1
    fi
else
    echo "ERROR: g++ compiler not found!"
    echo ""
    echo "Please install g++ or use CMake:"
    echo "  mkdir build && cd build && cmake .. && cmake --build ."
    exit 1
fi
