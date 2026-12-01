T = int(input())
while T > 0:
    a, b = map(int, input().split())
    if -a == b:
        print(0)
    elif a < 0 and b > 0:
        print(max(-a, b) - min(-a, b) - 1)
    elif a == 0 or b == 0:
        print(b - a - 1)
    else:
        print(b - a)
    T -= 1
