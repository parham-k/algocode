#include <algorithm>
#include <cstdint>
#include <iostream>
#include <limits>
#include <tuple>
#include <utility>
#include <vector>

using Score = std::pair<int64_t, uint64_t>;

constexpr uint64_t INF = std::numeric_limits<uint64_t>::max();

uint64_t get_cost(int a, int b, int c)
{
    if (a == b && b == c) {
        return INF;
    }
    if (a > b || b > c || a > c) {
        return 0;
    }
    uint64_t diff = static_cast<uint64_t>(std::min(int64_t(b) - a, int64_t(c) - b)) + 1;
    return 2 * diff;
}

bool can_reach(const std::vector<Score>& scores, int64_t target, uint64_t k)
{
    int64_t score;
    uint64_t cost, need;
    uint64_t used = 0;
    for (const auto& entry : scores) {
        std::tie(score, cost) = entry;
        if (score >= target) {
            continue;
        }
        need = static_cast<uint64_t>(target - score);
        if (cost == INF || cost > k - used || need > k - used - cost) {
            return false;
        }
        used += cost + need;
    }
    return true;
}

int64_t solve(const std::vector<Score>& scores, uint64_t k)
{
    int64_t start = std::numeric_limits<int64_t>::max();
    for (const auto& entry : scores) {
        start = std::min(start, entry.first);
    }
    int64_t end = start + static_cast<int64_t>(k);
    while (start < end) {
        int64_t mid = start + (end - start + 1) / 2;
        if (can_reach(scores, mid, k)) {
            start = mid;
        } else {
            end = mid - 1;
        }
    }
    return start;
}

int main()
{
    unsigned T, n;
    uint64_t k;
    int a, b, c;
    std::cin >> T;
    while (T--) {
        std::cin >> n >> k;
        std::vector<Score> scores;
        while (n--) {
            std::cin >> a >> b >> c;
            const auto score = (int64_t)a + (int64_t)b + (int64_t)c;
            const auto cost = get_cost(a, b, c);
            scores.emplace_back(std::make_pair(score, cost));
        }
        std::cout << solve(scores, k) << std::endl;
    }
    return 0;
}