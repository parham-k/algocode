#include <iostream>

int main() {
  int T, n, x;
  std::cin >> T;
  while (T--) {
    std::cin >> n;
    x = n / 2 + 1;
    for (int i = 0; i < n; i++) {
      if (i % 2 == 1) {
        std::cout << (i / 2 + 1) << " ";
      } else {
        std::cout << (x + i / 2) << " ";
      }
    }
    std::cout << std::endl;
  }
  return 0;
}