T = int(input())
while T > 0:
    input()
    red = True
    switches = 0
    for c in input():
        if (c == "B" and red) or (c == "R" and not red):
            switches += 1
        else:
            red = not red
    print(switches)
    T -= 1
