for _ in range(int(input())):
    n, clouds = int(input()), input()
    no = n % 2 == 1 or all(clouds[i] != clouds[i - 1] for i in range(1, len(clouds)))
    print("NO" if no else "YES")
