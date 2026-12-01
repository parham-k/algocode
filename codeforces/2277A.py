import collections

for _ in range(int(input())):
    (n, k), arr = map(int, input().split()), list(map(int, input().split()))
    c = collections.Counter(arr)
    n_smaller = 0
    for i in range(n + 1):
        n_smaller += c[i] - k
        if c[i] == 0 or n_smaller < 0:
            print(i)
            break
