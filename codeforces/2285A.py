T = int(input())
while T > 0:
    n = int(input())
    if n < 4:
        print(-1)
    else:
        print(4, 3, 2, 1, *range(n, 4, -1))
    T -= 1
