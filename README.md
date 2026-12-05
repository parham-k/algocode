# Algorithm and Coding Problems

<!-- BADGES:START -->
![Total Solved](https://img.shields.io/badge/Total%20Solved-58-brightgreen) ![Current Streak](https://img.shields.io/badge/Current%20Streak-2d-orange) ![Longest Streak](https://img.shields.io/badge/Longest%20Streak-3d-blue) ![Median / Active Day](https://img.shields.io/badge/Median%20/%20Active%20Day-10-purple) [![Notes](https://img.shields.io/badge/Notes-3-teal)](notes/README.md)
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
| Advent of Code | 0 | 5 | 0 | **5** |
| Codeforces | 12 | 20 | 0 | **32** |
| CSES | 2 | 0 | 19 | **21** |
| **Total** | **14** | **25** | **19** | **58** |

### Recent Solves

| Date | Site | Problem | Language |
| :--- | :--- | :--- | :---: |
| 2026-12-05 | CSES | [`1623_apple_division`](cses/01-introductory-problems/1623_apple_division.c) | C |
| 2026-12-05 | CSES | [`1622_creating_strings`](cses/01-introductory-problems/1622_creating_strings.c) | C |
| 2026-12-05 | CSES | [`2165_tower_of_hanoi`](cses/01-introductory-problems/2165_tower_of_hanoi.c) | C |
| 2026-12-04 | Advent of Code | [`day05`](advent-of-code/2026/day05.py) | Python |
| 2026-12-04 | CSES | [`1619_restaurant_customers`](cses/02-sorting-and-searching/1619_restaurant_customers.cpp) | C++ |
<!-- STATS:END -->