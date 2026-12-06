import collections
import functools
import itertools
import math
import operator
import sys


def parse_input(lines: list[str]) -> dict[int, set[int]]:
    graph = collections.defaultdict(set)
    for line in lines:
        k, v = line.split("-")
        k = int(k)
        for n in map(int, v.split(",")):
            graph[k].add(n)
            graph[n].add(k)
    return graph


def build_grid(graph: dict[int, set[int]]) -> list[list[int]]:
    n = int(math.sqrt(len(graph)))
    grid: list[list[int]] = [[0] * n for _ in range(n)]
    grid[0][0] = next(filter(lambda kv: len(kv[1]) == 2, graph.items()))[0]
    grid[0][1], grid[1][0] = graph[grid[0][0]]
    visited = {grid[0][0], grid[1][0], grid[0][1]}
    for i in range(2, n):
        nodes = graph[grid[0][i - 1]] - visited
        grid[0][i] = next(filter(lambda n: len(graph[n]) < 4, nodes))
        visited.add(grid[0][i])
        nodes = graph[grid[i - 1][0]] - visited
        grid[i][0] = next(filter(lambda n: len(graph[n]) < 4, nodes))
        visited.add(grid[i][0])
    for i in range(1, n):
        for j in range(1, n):
            nodes = (graph[grid[i - 1][j]] & graph[grid[i][j - 1]]) - visited
            grid[i][j] = nodes.pop()
            visited.add(grid[i][j])
    return grid


def find_corners(graph: dict[int, set[int]]) -> tuple[int, int, int, int]:
    # ordered by distance from the first one
    corners = {t[0] for t in filter(lambda kv: len(kv[1]) == 2, graph.items())}
    c0 = corners.pop()
    c1, c2 = graph[c0]
    visited = {c0}
    while len(graph[c1]) != 2:
        visited.add(c1)
        c1 = next(filter(lambda n: len(graph[n]) < 4, graph[c1] - visited))
    while len(graph[c2]) != 2:
        visited.add(c2)
        c2 = next(filter(lambda n: len(graph[n]) < 4, graph[c2] - visited))
    c3 = (corners - {c0, c1, c2}).pop()
    return c0, c1, c2, c3


def get_all_distances(source: int, graph: dict[int, set[int]]) -> dict[int, int]:
    dists: dict[int, int] = {source: 0}
    q = collections.deque([source])
    while len(q) > 0:
        n = q.popleft()
        for c in filter(lambda x: x not in dists, graph[n]):
            dists[c] = dists[n] + 1
            q.append(c)
    return dists


def transform(x: int, y: int, dx: int, dy: int, flip: bool) -> tuple[int, int]:
    return (dx * y, dy * x) if flip else (dx * x, dy * y)


def find_coordinates(
    graph: dict[int, set[int]],
    known: dict[int, tuple[int, int]],
    destination: int,
) -> tuple[int, int]:
    grid = build_grid(graph)
    index = {grid[i][j]: (i, j) for i in range(len(grid)) for j in range(len(grid))}
    anchors = [(index[i], pos) for i, pos in known.items()]
    (u0, v0), (x0, y0) = anchors.pop()
    for flip, dx, dy in itertools.product((True, False), (-1, 1), (-1, 1)):
        f = functools.partial(transform, dx=dx, dy=dy, flip=flip)
        x1, y1 = f(u0, v0)
        t = x0 - x1, y0 - y1
        if all(tuple(map(operator.add, f(u, v), t)) == xy for (u, v), xy in anchors):
            tx, ty = t
            dx, dy = f(*index[destination])
            return dx + tx, dy + ty
    raise RuntimeError


def part1() -> None:
    grid = build_grid(parse_input(sys.stdin.read().splitlines()))
    print(grid[len(grid) // 2][len(grid) // 2])


def part2() -> None:
    graph = parse_input(sys.stdin.read().splitlines())
    known = {1: (47, 30), 2: (29, 59), 3: (56, 35)}
    x, y = find_coordinates(graph, known, 2026)
    print(f"{x},{y}")


if __name__ == "__main__":
    part2()
