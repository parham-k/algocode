def solve(arr: list[int]) -> int:
    a, b = 0, 0
    for x in sorted(arr, reverse=True):
        if a <= b:
            a += 2**x
        else:
            b += 2**x
    return a * b


def main():
    T = int(input())
    while T > 0:
        input()
        print(solve(list(map(int, input().split()))))
        T -= 1


if __name__ == "__main__":
    main()
