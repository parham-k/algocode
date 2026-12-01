import math

for _ in range(int(input())):
    n, a, b = map(int, input().split())
    l1 = math.lcm(a, b)
    print(math.lcm(n, l1) // l1)
