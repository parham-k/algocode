#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    unsigned n, a, b;
    std::cin >> n;
    std::vector<std::pair<unsigned, unsigned>> times;
    while (n--) {
        std::cin >> a >> b;
        times.emplace_back(a, b);
    }
    std::sort(times.begin(), times.end(), [](const auto& a, const auto& b) {
        return a.second < b.second;
    });
    unsigned ans = 0, end = 0;
    for (auto& t : times) {
        if (t.first >= end) {
            end = t.second;
            ++ans;
        }
    }
    std::cout << ans << std::endl;
    return 0;
}