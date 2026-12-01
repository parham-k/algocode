T = int(input())
while T > 0:
    a = sorted(map(int, input().split()))
    print("YES" if a[0] + 1 == a[1] == a[2] - 1 else "NO")
    T -= 1
