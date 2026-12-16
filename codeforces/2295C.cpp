#include <iostream>
#include <string>
#include <vector>

std::string solve(const std::vector<uint64_t>& nums, uint64_t x)
{
    std::string ans;
    uint64_t prev = nums.front();
    for (auto a : nums) {
        if (a >= prev) {
            prev = a;
            ans.push_back('-');
            continue;
        }
        uint64_t mul = a * x, add = a + x;
        if (mul < prev && add < prev) {
            return "-1";
        }
        if ((add >= prev && add <= mul) || mul < prev) {
            prev = add;
            ans.push_back('+');
        } else {
            prev = mul;
            ans.push_back('*');
        }
    }
    return ans;
}

int main()
{
    unsigned t, n, x, a;
    std::vector<uint64_t> nums;
    std::cin >> t;
    while (t--) {
        std::cin >> n >> x;
        nums.clear();
        while (n--) {
            std::cin >> a;
            nums.push_back(a);
        }
        std::cout << solve(nums, x) << std::endl;
    }
    return 0;
}