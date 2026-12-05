import collections


def apply(button: str, current: int, max_showable: int | None = 9999) -> int:
    if button[1] == "*":
        res = current * int(button[2])
    elif button[1] == "/":
        res = current // int(button[2])
    elif button[2] == "-":
        res = int(str(current).replace(button[1], button[4]))
    elif button == "[oct]":
        res = int(oct(int(current))[2:])
    elif button == "[bksp]":
        res = current // 10
    else:
        res = current * 10 + int(button[1])
    return res if max_showable is None or res <= max_showable else current


def find_sum(buttons: list[str], max_presses: int | None = None) -> int:
    index: dict[int, dict[str, int]] = {}
    q = collections.deque([(0, 0)])
    while len(q) > 0:
        current, num_presses = q.popleft()
        if (max_presses is not None and num_presses > max_presses) or current in index:
            continue
        index[current] = {}
        for b in buttons:
            index[current][b] = apply(b, current)
            q.append((index[current][b], num_presses + 1))
    return sum(index.keys())


if __name__ == "__main__":
    print(find_sum(input().split()))
