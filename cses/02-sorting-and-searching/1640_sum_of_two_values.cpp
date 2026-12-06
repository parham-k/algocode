#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    unsigned n, x, a;
    std::vector<std::pair<unsigned, size_t>> vals;
    std::cin >> n >> x;
    for (size_t i = 0; i < n; i++) {
        std::cin >> a;
        vals.emplace_back(a, i + 1);
    }
    std::sort(vals.begin(), vals.end());
    for (auto& p1 : vals) {
        if (p1.first >= x) {
            continue;
        }
        auto it = std::lower_bound(vals.begin(), vals.end(), x - p1.first, [](auto& a, auto& b) {
            return a.first < b;
        });
        while (it != vals.end() && (*it).second == p1.second) {
            ++it;
        }
        if (it == vals.end()) {
            continue;
        }
        if ((*it).first + p1.first != x) {
            continue;
        }
        std::cout << p1.second << " " << (*it).second << std::endl;
        return 0;
    }
    std::cout << "IMPOSSIBLE" << std::endl;
    return 0;
}