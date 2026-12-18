# Micro-CT Simulation (C)

This project simulates the basic working principle of a **Micro-CT** device on a 3x3 matrix in C.

## What Does It Do?
1. Takes a 3x3 object from the user (`1` = solid, `0` = empty).
2. Scans the object horizontally (0°) and vertically (90°) to calculate row and column sums.
3. Combines these sums to generate a density map (*Reconstruction*).
4. Finds and prints the location (`[row][column]`) of the lowest density area (weak spot/void).

## Concepts Used
- `struct` and pointers (`->` operator)
- Call by Reference
- Multidimensional arrays
- Input validation with `do-while`

## How to Run
```bash
gcc main.c -o micro_ct
./micro_ct

1 1 1
1 0 1
1 1 1

6 5 6
5 4 5
6 5 6

Analysis -> Min Density: 4 | Max Density: 6
Weak Spot: [1][1] (Value: 4)
