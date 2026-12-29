#!/bin/sh
# Builds the socialnet executable.
set -e
cd "$(dirname "$0")"
g++ -std=c++11 -O2 -Wall -Wextra main.cpp social_network.cpp avl_tree.cpp -o socialnet
echo "Built ./socialnet"
