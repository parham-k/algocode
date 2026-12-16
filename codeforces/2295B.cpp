#include <cmath>
#include <iostream>
#include <queue>
#include <stdint.h>

uint64_t solve(unsigned n)
{
    unsigned p;
    std::priority_queue<std::pair<unsigned, int>> q;
    for (int i = 0; i < n; i++) {
        std::cin >> p;
        q.emplace(p, i);
    }
    int pos = 0;
    uint64_t ans = 0;
    while (!q.empty()) {
        ans += static_cast<uint64_t>(std::abs(pos - q.top().second));
        pos = q.top().second;
        q.pop();
    }
    return ans;
}

int main()
{
    unsigned t, n;
    std::cin >> t;
    while (t--) {
        std::cin >> n;
        std::cout << solve(n) << std::endl;
    }
    return 0;
}