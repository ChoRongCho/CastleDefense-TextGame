#!/bin/bash

g++ -std=c++17 -Wall -O2 -Iinclude \
    src/main.cc src/env.cc src/acher.cc src/enemy.cc \
    -o main

if [ $? -eq 0 ]; then
    echo "Build success: ./main"
else
    echo "Build failed"
fi