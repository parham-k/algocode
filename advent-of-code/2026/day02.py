import collections
import itertools
import os
import sys
import typing

WAYPOINTS = "roygbv"
INDEX = {c: i for i, c in enumerate(WAYPOINTS)}


def move(a: str, b: str) -> int:
    return (INDEX[b] - INDEX[a] - 1) % len(INDEX) + 1


def get_distance(program: str | typing.Iterator[str]) -> int:
    # part 1
    pairs = itertools.pairwise(itertools.chain("r", program))
    return sum(move(c1, c2) for c1, c2 in pairs)


def get_max_distance(program: str) -> int:
    # part 2
    counts = collections.Counter(program)
    repeats = (counts.total() - len(counts)) * len(WAYPOINTS)
    jumps = filter(counts.get, itertools.chain("r", WAYPOINTS[:0:-1]))
    return get_distance(jumps) + repeats


if __name__ == "__main__":
    print(*(get_max_distance(p) for p in sys.stdin.read().splitlines()), sep=os.linesep)
