#include <algorithm>
#include <iostream>
#include <vector>

uint64_t max_joy_points(std::vector<unsigned> joys, unsigned juice_fruits, unsigned juice_points)
{
    uint64_t points = 0;
    std::make_heap(joys.begin(), joys.end(), std::greater<>{});
    unsigned i = 0;
    uint64_t joy = 0;
    while (!joys.empty()) {
        std::pop_heap(joys.begin(), joys.end(), std::greater<>{});
        joy += joys.back();
        joys.pop_back();
        if (++i == juice_fruits) {
            points += std::max(joy, (uint64_t)juice_points);
            joy = 0;
            i = 0;
        }
    }
    points += joy;
    return points;
}

int main(int, char**)
{
    unsigned T, n, k, p, a_i;
    std::cin >> T;
    while (T--) {
        std::cin >> n >> k >> p;
        std::vector<unsigned> a;
        while (n--) {
            std::cin >> a_i;
            a.push_back(a_i);
        }
        std::cout << max_joy_points(a, k, p) << std::endl;
    }
    return 0;
}