import sys


def is_valid(barcode: str, step: int) -> bool:
    for i in range(step):
        seen = None
        for j in range(i, len(barcode), step):
            if barcode[j] != "?" and seen is not None and barcode[j] != seen:
                return False
            elif barcode[j] != "?":
                seen = barcode[j]
    return True


def solve(barcode: str) -> int:
    for step in range(1, len(barcode)):
        if is_valid(barcode, step):
            return step
    return len(barcode)


if __name__ == "__main__":
    print(solve("".join(sys.stdin.read().splitlines())))
