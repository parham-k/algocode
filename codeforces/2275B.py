T = int(input())
while T > 0:
    n = int(input())
    mem = []
    not_printed = set(range(1, n + 1))
    for i, c in enumerate(input()):
        if c == "1":
            mem.append(i + 1)
        elif c == "2" and mem:
            not_printed.remove(mem.pop())
        else:
            not_printed.remove(i + 1)
    print(len(not_printed))
    print(*not_printed)
    T -= 1
