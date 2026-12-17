#include <iostream>
#include <set>

int main()
{
    unsigned n, k;
    std::cin >> n;
    std::multiset<unsigned> ms;
    for (unsigned i = 0; i < n; i++) {
        std::cin >> k;
        auto it = ms.upper_bound(k);
        if (it != ms.end()) {
            ms.erase(it);
        }
        ms.insert(k);
    }
    std::cout << ms.size() << std::endl;
    return 0;
}