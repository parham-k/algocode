#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    unsigned n, a, b;
    std::cin >> n;
    std::vector<std::pair<int, int>> times;
    while (n--) {
        std::cin >> a >> b;
        times.emplace_back(a, 1);
        times.emplace_back(b, -1);
    }
    std::sort(times.begin(), times.end());
    int ans = 0, curr = 0;
    for (auto& p : times) {
        curr += p.second;
        ans = std::max(ans, curr);
    }
    std::cout << ans << std::endl;
    return 0;
}