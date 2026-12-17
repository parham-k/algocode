#include <iostream>
#include <unordered_map>

int main()
{
    unsigned n, k;
    std::cin >> n;
    size_t ans = 0, left = 0;
    std::unordered_map<size_t, size_t> seen;
    seen.reserve(n);
    for (unsigned right = 0; right < n; right++) {
        std::cin >> k;
        auto [it, inserted] = seen.try_emplace(k, right);
        if (!inserted) {
            left = std::max(left, it->second + 1);
            it->second = right;
        }
        ans = std::max(right - left + 1, ans);
    }
    std::cout << ans << std::endl;
    return 0;
}