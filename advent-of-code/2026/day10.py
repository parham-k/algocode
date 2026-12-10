import collections
import heapq
import itertools
import math
import sys
import typing

Cell = typing.NamedTuple("Cell", (("row", int), ("col", int)))
State = typing.NamedTuple(
    "State", (("heuristic", int), ("cost", int), ("cells", tuple[Cell, ...]))
)

MOVES = ((-1, 0), (1, 0), (0, -1), (0, 1))


def manhattan(c1: Cell, c2: Cell) -> int:
    return abs(c1[0] - c2[0]) + abs(c1[1] - c2[1])


def get_dist_from_goal(grid: list[str], goal: Cell) -> dict[Cell, int]:
    dists = {goal: 0}
    q = collections.deque([goal])
    while len(q) > 0:
        cell = q.popleft()
        n_d = dists[cell] + 1
        for dr, dc in MOVES:
            r, c = cell.row + dr, cell.col + dc
            if grid[r][c] == "#":
                continue
            neighbour = Cell(r, c)
            if neighbour not in dists:
                dists[neighbour] = n_d
                q.append(neighbour)
    return dists


def a_star(
    grid: list[str],
    starts: tuple[Cell, ...],
    goals: tuple[Cell, ...],
) -> int:
    dists = [get_dist_from_goal(grid, g) for g in goals]
    dist = max(d[c] for d, c in zip(dists, starts))
    open_set = [State(dist, 0, starts)]
    lowest_cost = {starts: 0}
    while len(open_set) > 0:
        _, cost, cells = heapq.heappop(open_set)
        if cells == goals:
            return cost
        if cells in lowest_cost and lowest_cost[cells] < cost:
            continue
        for dr, dc in MOVES:
            next_cells = []
            for cell, goal in zip(cells, goals):
                if cell == goal:
                    next_cells.append(cell)
                    continue
                r, c = cell.row + dr, cell.col + dc
                next_cells.append(cell if grid[r][c] == "#" else Cell(r, c))
            neighbour = tuple(next_cells)
            n_cost = cost + 1
            if neighbour in lowest_cost and lowest_cost[neighbour] <= n_cost:
                continue
            lowest_cost[neighbour] = n_cost
            dist = max(d[c] for d, c in zip(dists, neighbour))
            n_state = State(n_cost + dist, n_cost, neighbour)
            heapq.heappush(open_set, n_state)
    raise RuntimeError(f"No path found from {starts} to {goals}")


def solve(grid: list[str]) -> int:
    robots = tuple(Cell(1, j) for j, c in enumerate(grid[1]) if c == "@")
    shelters = tuple(Cell(len(grid) - 2, j) for j, c in enumerate(grid[-2]) if c == "S")
    # return sum(a_star(grid, (r,), (s,)) for r, s in zip(robots, shelters)) # part 1
    return a_star(grid, robots, shelters)  # part 2


def main() -> None:
    groups = itertools.groupby(sys.stdin.read().splitlines(), lambda line: line == "")
    regions = [list(line) for is_empty, line in groups if not is_empty]
    ans = math.prod(map(solve, regions))
    print(ans)


if __name__ == "__main__":
    main()
