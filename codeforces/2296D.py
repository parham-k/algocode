import collections
import os

counts = collections.defaultdict(set)
for _ in range(int(input())):
    owner, num_files = input().split()
    files = (input() for _ in range(int(num_files)))
    for f in files:
        counts[f].add(owner)

ans = [k for k, v in counts.items() if len(v) > 1]
print(len(ans), *ans, sep=os.linesep)
