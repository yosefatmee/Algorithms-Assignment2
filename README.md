# Algorithms Assignment 2

## Campus Route Planning
## Team Members

- Yosef atme
- Lana Elmaraane 

## Development Environment

- Language: C++17
- Compiler: g++ 15.2.0
- Environment: Ubuntu (WSL2)

## Project Overview

This project implements two graph algorithms in C++17:
- Prim's algorithm for Minimum Spanning Tree (MST).
- Dijkstra's algorithm for Shortest Path.

## Project Files

- Graph.h - Graph data structures.
- Algorithms.h - Algorithm declarations.
- Algorithms.cpp - Algorithm implementations.
- main.cpp - Input and output handling.
- tests.cpp - Automated tests.
- doctest.h - Testing framework.
- testdata/sample.in - Sample input.
- testdata/sample.out - Expected output.

## Compilation

```bash
g++ -std=c++17 main.cpp Algorithms.cpp -o campus
```

## Run the Program

```bash
./campus < testdata/sample.in
```

## Compile Tests

```bash
g++ -std=c++17 tests.cpp Algorithms.cpp -o tests
```

## Run Tests

```bash
./tests
```
