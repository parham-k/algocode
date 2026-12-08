#include <iostream>
#include <unordered_map>
#include <vector>

uint64_t solve(const std::vector<int> nums)
{
    uint64_t ans = 0;
    std::vector<int64_t> prefix(nums.size());
    prefix[0] = nums[0];
    for (size_t i = 1; i < nums.size(); i++) {
        prefix[i] = nums[i] + prefix[i - 1];
    }
    const auto total = prefix.back();
    std::unordered_map<int, int64_t> suffix;
    for (ssize_t i = nums.size() - 2; i >= 0; i--) {
        if (total == -1 && prefix[i] == -1) {
            ans += nums.size() - i - 2;
        } else if (prefix[i] != -1 && (total - prefix[i]) % (prefix[i] + 1) == 0) {
            ans += suffix[(total - prefix[i]) / (prefix[i] + 1)];
        }
        ++suffix[total - prefix[i]];
    }
    return ans;
}

int main()
{
    unsigned t, n, a_i;
    std::cin >> t;
    std::vector<int> a;
    while (t--) {
        std::cin >> n;
        while (n--) {
            std::cin >> a_i;
            a.push_back(a_i);
        }
        std::cout << solve(a) << std::endl;
        ;
        a.clear();
    }
    return 0;
}