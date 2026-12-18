#include <chrono>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <vector>

constexpr uint64_t MOD = 1000000000 + 7;

struct hash_fn {
    static uint64_t splitmix64(uint64_t x)
    {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const
    {
        static const uint64_t FIXED_RANDOM =
          std::chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

uint64_t solve(const std::vector<unsigned> nums)
{
    uint64_t ans = 1;
    std::unordered_map<unsigned, unsigned, hash_fn> counts;
    for (auto x : nums) {
        auto it = counts.find(x);
        if (it == counts.end()) {
            counts[x] = 1;
        } else {
            ++(it->second);
        }
    }
    for (const auto& [x, c] : counts) {
        ans = (ans * (c + 1)) % MOD;
    }
    return (ans + MOD - 1) % MOD;
}

int main()
{
    unsigned n, x;
    std::cin >> n;
    std::vector<unsigned> nums;
    while (n--) {
        std::cin >> x;
        nums.push_back(x);
    }
    std::cout << solve(nums) << std::endl;
    return 0;
}