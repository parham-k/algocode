#include <chrono>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <vector>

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

uint64_t solve(const std::vector<unsigned>& arr)
{
    uint64_t ans = 0;
    std::unordered_map<unsigned, unsigned, hash_fn> seen;
    size_t left = 0;
    for (size_t right = 0; right < arr.size(); right++) {
        auto it = seen.find(arr[right]);
        if (it != seen.end() && it->second >= left) {
            left = it->second + 1;
        }
        seen[arr[right]] = right;
        ans += right - left + 1;
    }
    return ans;
}

int main()
{
    unsigned n, x;
    std::cin >> n;
    std::vector<unsigned> arr;
    arr.reserve(n);
    while (n--) {
        std::cin >> x;
        arr.push_back(x);
    }
    std::cout << solve(arr) << std::endl;
    return 0;
}