import operator
import sys

Interval = tuple[int, int]


class Instruction:
    def __init__(self, command: str) -> None:
        tokens = command.split()
        if tokens[2] == "acc":
            self._sgn = 1
            self._op2 = int(tokens[4])
        else:
            self._sgn = -1
            self._op2 = int(tokens[2])
        if len(tokens) > 5 and tokens[-2] == ">":
            self._cond, self._thresh = operator.gt, int(tokens[-1])
        elif len(tokens) > 5:
            self._cond, self._thresh = operator.lt, int(tokens[-1])
        else:
            self._cond, self._thresh = lambda *_: True, None

    def get_result(self, acc: int) -> int:
        return self._sgn * acc + self._op2 if self._cond(acc, self._thresh) else acc  # pyright: ignore[reportArgumentType]

    def inverse(self, min_acc: int, max_acc: int) -> list[Interval]:
        if self._sgn == 1:
            true_start = min_acc - self._op2
            true_end = max_acc - self._op2
        else:
            true_start = self._op2 - max_acc
            true_end = self._op2 - min_acc
        if self._thresh is None:
            return [(true_start, true_end)]
        if self._cond is operator.gt:
            true_start = max(true_start, self._thresh + 1)
            false_start = min_acc
            false_end = min(max_acc, self._thresh)
        else:
            true_end = min(true_end, self._thresh - 1)
            false_start = max(min_acc, self._thresh)
            false_end = max_acc
        ranges = []
        if true_start <= true_end:
            ranges.append((true_start, true_end))
        if false_start <= false_end:
            ranges.append((false_start, false_end))
        return ranges


def merge(intervals: list[Interval]) -> list[Interval]:
    if not intervals:
        return []
    intervals.sort()
    merged = [intervals[0]]
    for start, end in intervals[1:]:
        prev_start, prev_end = merged[-1]
        if start <= prev_end + 1:
            merged[-1] = (prev_start, max(prev_end, end))
        else:
            merged.append((start, end))
    return merged


def part1() -> None:
    instructions = (Instruction(line) for line in sys.stdin.read().splitlines())
    acc = 2026
    for instruction in instructions:
        acc = instruction.get_result(acc)
    print(acc)


def part2() -> None:
    instructions = [Instruction(line) for line in sys.stdin.read().splitlines()]
    intervals = [(2026, 2026)]
    for inst in reversed(instructions):
        next_intervals = []
        for start, end in intervals:
            next_intervals.extend(inst.inverse(start, end))
        intervals = merge(next_intervals)
    print(sum(hi - lo + 1 for lo, hi in intervals))


if __name__ == "__main__":
    part2()
