import operator

for _ in range(int(input())):
    n = list(map(int, input().split()))
    print("PRS"[max(enumerate(n), key=operator.itemgetter(1))[0]] * sum(n))
