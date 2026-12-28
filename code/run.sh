#!/usr/bin/env bash
set -eu
mkdir -p data
g++ -std=c++17 -O3 simulate.cpp -o simulation
./simulation > data/validation.txt
for pair in "100 1500" "200 900" "500 400" "1000 220" "2000 100" "4000 45"; do
    set -- $pair
    ./simulation "$1" "$2" "$((99731+$1))" > "data/n$1.csv"
done
