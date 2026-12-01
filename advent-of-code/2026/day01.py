import collections
import heapq
import math
import sys


def part1(ids: list[int]) -> int:
    counts = collections.Counter(ids)
    return math.prod(i for i, _ in counts.most_common(3))


def part2(ids: list[int]) -> int:
    counts = collections.Counter(ids)
    smallest = heapq.nsmallest(3, counts.items(), key=lambda x: x[1])
    return math.prod(i for i, _ in smallest)


if __name__ == "__main__":
    print(part2(list(map(int, sys.stdin.read().splitlines()))))
