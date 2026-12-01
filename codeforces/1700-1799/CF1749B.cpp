#include <iostream>

int main() {
    int T = 0;
    std::cin >> T;
    while (T--) {
        uint64_t ans = 0, max_b = 0;
        int n;
        std::cin >> n;
        for (int i = 0; i < n; i++) {
            int h;
            std::cin >> h;
            ans += h;
        }
        for (int i = 0; i < n; i++) {
            int b;
            std::cin >> b;
            ans += b;
            if (b > max_b) {
                max_b = b;
            }
        }
        std::cout << (ans - max_b) << std::endl;
    }
    return 0;
}