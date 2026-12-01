T = int(input())
for _ in range(T):
    n = int(input())
    a = sorted(map(int, input().split()))
    left, right = [], []
    ans = 0
    for x in a:
        if not left or left[-1] != x:
            left.append(x)
            ans += 1
        else:
            if not right or right[-1] != x:
                ans += 1
            right.append(x)
    print(ans)
    print(*(left + right[::-1]))
