# Algorithm and Coding Problems

<!-- BADGES:START -->
![Total Solved](https://img.shields.io/badge/Total%20Solved-43-brightgreen) ![Current Streak](https://img.shields.io/badge/Current%20Streak-3d-orange) ![Longest Streak](https://img.shields.io/badge/Longest%20Streak-3d-blue) ![Median / Active Day](https://img.shields.io/badge/Median%20/%20Active%20Day-11-purple) [![Notes](https://img.shields.io/badge/Notes-1-teal)](notes/README.md)
<!-- BADGES:END -->

A personal archive of my solutions to algorithmic and coding problems, written (mostly) in C++ and Python.

In an era where AI can spit out solutions in seconds, this repo is my way of keeping my coding and algorithm fundamentals sharp. I've worked through these problems from scratch, without AI-generated code.

*Note: Solutions for **Project Euler** and **Rosalind** are intentionally excluded via `.gitignore` to respect their policies against publishing public solutions.*

`.vscode` contains configuration files to run, debug, and test the currently open `.cpp` or `.py` file with a keyboard shortcut using the **Auto Debug** extension.

**Reusable ideas and implementations are all in [`notes/`](notes/README.md).**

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
| Advent of Code | 0 | 2 | 0 | **2** |
| Codeforces | 11 | 20 | 0 | **31** |
| CSES | 0 | 0 | 10 | **10** |
| **Total** | **11** | **22** | **10** | **43** |

### Recent Solves

| Date | Site | Problem | Language |
| :--- | :--- | :--- | :---: |
| 2026-12-02 | CSES | [`1618_trailing_zeros`](cses/01-introductory-problems/1618_trailing_zeros.c) | C |
| 2026-12-02 | Advent of Code | [`day02`](advent-of-code/2026/day02.py) | Python |
| 2026-12-02 | CSES | [`1617_bit_strings`](cses/01-introductory-problems/1617_bit_strings.c) | C |
| 2026-12-02 | CSES | [`1092_two_sets`](cses/01-introductory-problems/1092_two_sets.c) | C |
| 2026-12-01 | CSES | [`1072_two_knights`](cses/01-introductory-problems/1072_two_knights.c) | C |
<!-- STATS:END -->