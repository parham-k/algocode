for _ in range(int(input())):
    n, a = int(input()), list(map(int, input().split()))
    print("Alice" if a[0] > min(a[1:]) else "Bob")
