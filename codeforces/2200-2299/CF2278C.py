for _ in range(int(input())):
    _, nums = input(), list(map(int, input().split()))
    s = nums[0] + nums[-1]
    inner = False
    for i in range(1, len(nums) - 1):
        inner = inner or nums[i] != 1
        s += nums[i]
    if inner:
        print(s - 1)
    elif nums[0] == 1 and nums[-1] == 1:
        print(-1)
    else:
        print(s - len(nums) + 1)
