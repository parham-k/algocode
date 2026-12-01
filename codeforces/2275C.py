import collections
import random

HASH_XOR = random.getrandbits(64)

T = int(input())
for _ in range(T):
    n = int(input())
    a = list(map(int, input().split()))
    love = collections.defaultdict(set)
    ans = 0
    for i in range(n - 4):
        k = (a[i] + a[i + 2] - a[i + 4]) ^ HASH_XOR
        ans += len(love[k]) - int(i - 2 in love[k]) - int(i - 4 in love[k])
        love[k].add(i)
    print(ans)
