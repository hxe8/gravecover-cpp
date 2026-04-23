# gravecover

Sparse exact-cover search in modern C++.

This repository is intentionally small and cold. No dashboard, no bright language, no theater.
It reduces constrained grid problems to exact cover, then walks the search space with a dancing-links core.

Current target:
- partial Latin square completion

## Why this exists

Most repos try hard to look difficult.
This one just is.

The engine is generic enough to host other exact-cover reductions later:
- Sudoku
- polyomino packing
- timetable generation
- incidence problems
- sparse assignment search

## Build

```bash
cmake -S . -B build
cmake --build build --config Release
```

## Run

```bash
./build/gravecover --size 4 --grid examples/ls4.txt
```

Input format:
- one row per line
- values are space separated
- `0` means unknown

Example:

```text
1 0 0 4
0 4 1 0
0 1 4 0
4 0 0 1
```

## Output

The solver prints:
- the solved grid
- node visits
- branch count
- elapsed time

## Layout

```text
src/
  cover/      dancing-links core
  problem/    reductions from problem space to exact cover
  util/       CLI parsing
tests/        smoke test
examples/     sample grids
```

## Notes

- modern C++20
- no external dependencies
- low-noise code style
- built to be read by people who can read
