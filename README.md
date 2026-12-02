# Algorithm and Coding Problems

<!-- BADGES:START -->
![Total Solved](https://img.shields.io/badge/Total%20Solved-43-brightgreen) ![Current Streak](https://img.shields.io/badge/Current%20Streak-2d-orange) ![Longest Streak](https://img.shields.io/badge/Longest%20Streak-2d-blue) ![Median / Active Day](https://img.shields.io/badge/Median%20/%20Active%20Day-18.5-purple)
<!-- BADGES:END -->

A personal archive of my solutions to algorithmic and coding problems, written (mostly) in C++ and Python.

In an era where AI can spit out solutions in seconds, this repo is my way of keeping my coding and algorithm fundamentals sharp. I've worked through these problems from scratch, without AI-generated code.

*Note: Solutions for **Project Euler** and **Rosalind** are intentionally excluded via `.gitignore` to respect their policies against publishing public solutions.*

`.vscode` contains configuration files to run, debug, and test the currently open `.cpp` or `.py` file with a keyboard shortcut using the **Auto Debug** extension.

### Usage

1. Paste the sample input into `input.txt` and the expected output into `output.txt` in the root directory (both are gitignored).
2. Open any `.cpp` or `.py` solution file.
3. Select **`auto`** in the Run & Debug panel and press **`F5`** (or **`Ctrl + F5`** to run without breakpoints).

VS Code will automatically:

* Detect the file language (and compile with `g++ -std=c++20` to `/tmp/sol.out` if it's C++).
* Run the file using `input.txt` as `stdin` and write the result to `/tmp/actual.txt`.
* Run `diff -wu` against `output.txt` and print `PASSED` if the outputs match, or show the diff if they don't.

### Stats

<!-- STATS:START -->
| Site | C++ | Python | C | Total |
| :--- | :---: | :---: | :---: | :---: |
| Advent of Code | 0 | 1 | 0 | **1** |
| Codeforces | 11 | 20 | 0 | **31** |
| CSES | 0 | 0 | 5 | **5** |
| Project Euler | 0 | 6 | 0 | **6** |
| **Total** | **11** | **27** | **5** | **43** |

### Recent Solves

| Date | Site | Problem | Language |
| :--- | :--- | :--- | :---: |
| 2026-12-01 | CSES | [`1068_weird_algorithm`](cses/01-introductory-problems/1068_weird_algorithm.c) | C |
| 2026-12-01 | CSES | [`1069_repetitions`](cses/01-introductory-problems/1069_repetitions.c) | C |
| 2026-12-01 | CSES | [`1070_permutations`](cses/01-introductory-problems/1070_permutations.c) | C |
| 2026-12-01 | CSES | [`1083_missing_number`](cses/01-introductory-problems/1083_missing_number.c) | C |
| 2026-12-01 | CSES | [`1094_increasing_array`](cses/01-introductory-problems/1094_increasing_array.c) | C |
<!-- STATS:END -->