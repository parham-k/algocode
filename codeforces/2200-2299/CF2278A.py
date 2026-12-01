import collections

GOAL = {c: 1 for c in "six"}


def solve(a: str, b: str) -> bool:
    c_a = collections.Counter(a)
    c_b = collections.Counter(b)
    return c_a >= c_b and c_a - c_b == GOAL


def main() -> None:
    for _ in range(int(input())):
        _, a, b = input(), input(), input()
        print("YES" if solve(a, b) else "NO")


if __name__ == "__main__":
    main()
