for _ in range(int(input())):
    n = int(input())
    k = (n + 1) // 2
    print(k)
    for i in range(k):
        print(3 * i + 1, 3 * (n - i))
