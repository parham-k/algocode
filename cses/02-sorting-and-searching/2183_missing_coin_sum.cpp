#include <cstdint>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

int main()
{
    unsigned n, x;
    std::vector<unsigned> a;
    std::cin >> n;
    while (n--) {
        std::cin >> x;
        a.push_back(x);
    }
    std::priority_queue<unsigned, std::vector<unsigned>, std::greater<>> q(a.begin(), a.end());
    uint64_t ans = 1;
    while (!q.empty() && q.top() <= ans) {
        ans += q.top();
        q.pop();
    }
    std::cout << ans << std::endl;
    return 0;
}