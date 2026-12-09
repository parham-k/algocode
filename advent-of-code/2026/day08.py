import math
import sys
import typing

InputData = typing.NamedTuple(
    "InputData", (("seed", str), ("start", int), ("length", int))
)


def get_char(base: str, pos: int) -> str:
    while pos >= len(base):
        d = pos - len(base)
        k = (math.isqrt(8 * d + 1) - 1) // 2 + 1
        start = k * (k - 1) // 2
        r = d - start
        pos = 2 * (k - 1) - r
    return base[pos]


def get_password(base: str, offset: int, length: int) -> str:
    return "".join(get_char(base, offset + i) for i in range(length))


def read_input() -> InputData:
    seed, start, length = "", 0, 0
    for line in sys.stdin.read().splitlines():
        split = line.find(":")
        key = line[:split]
        if key.lower() == "seed":
            seed = line[split + 2 :]
        elif key.endswith("start"):
            start = int(line[split + 2 :])
        elif key.endswith("length"):
            length = int(line[split + 2 :])
    return InputData(seed, start, length)


def part1() -> None:
    data = read_input()
    print(get_password(data.seed, data.start - 1, data.length))


def part2() -> None:
    data = read_input()
    print(get_password(data.seed, data.start - 1 + 100000000000000, data.length))


if __name__ == "__main__":
    part2()
