#include <iostream>
#include <set>

int main()
{
    unsigned n, m, h, t;
    std::cin >> n >> m;
    std::multiset<unsigned> prices;
    while (n--) {
        std::cin >> h;
        prices.insert(h);
    }
    while (m--) {
        std::cin >> t;
        auto it = prices.upper_bound(t);
        if (it == prices.begin()) {
            std::cout << -1 << std::endl;
        } else {
            --it;
            std::cout << *it << std::endl;
            prices.erase(it);
        }
    }
    return 0;
}