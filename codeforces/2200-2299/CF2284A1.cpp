#include <iostream>

int main(int argc, char* argv[])
{
    unsigned T, n;
    std::cin >> T;
    while (T--) {
        std::cin >> n;
        if (n % 2 == 0) {
            std::cout << (n / 2) * (n / 2) << std::endl;
        } else {
            std::cout << (n / 2) * (n / 2 + 1) << std::endl;
        }
    }
    return 0;
}