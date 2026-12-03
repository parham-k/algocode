import itertools
import sys


def count_squares(grid: list[str]) -> int:
    num_squares = 0
    for i, row in enumerate(grid):
        cols = [j for j, ch in enumerate(row) if ch == "#"]
        for j0, j1 in itertools.combinations(cols, 2):
            d = j1 - j0
            if i + d < len(grid) and grid[i + d][j0] == "#" and grid[i + d][j1] == "#":
                num_squares += 1
    return num_squares


def count_rotated_squares(grid: list[str]) -> int:
    pairs = itertools.product(range(len(grid)), range(len(grid[0])))
    trees = {(i, j) for i, j in pairs if grid[i][j] == "#"}
    num_squares = 0
    for (r1, c1), (r2, c2) in itertools.combinations(trees, 2):
        dr, dc = r2 - r1, c2 - c1
        if (r1 - dc, c1 + dr) in trees and (r2 - dc, c2 + dr) in trees:
            num_squares += 1
        if (r1 + dc, c1 - dr) in trees and (r2 + dc, c2 - dr) in trees:
            num_squares += 1
    return num_squares // 4


if __name__ == "__main__":
    print(count_rotated_squares(sys.stdin.read().splitlines()))
