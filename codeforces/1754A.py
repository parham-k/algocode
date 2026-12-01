for _ in range(int(input())):
    n, s = int(input()), input()
    q = 0
    for c in s:
        if c == 'Q':
            q += 1
        elif c == 'A':
            q = max(q - 1, 0)
    print("No" if q > 0 else "Yes")
