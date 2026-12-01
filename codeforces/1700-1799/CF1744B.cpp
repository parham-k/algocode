#include <iostream>

using ull = unsigned long long;

int main() {
  int T, n, q;
  std::cin >> T;
  while (T--) {
    std::cin >> n >> q;
    ull s = 0, x, p, n0 = 0, n1 = 0;
    while (n--) {
      std::cin >> x;
      s += x;
      if (x % 2 == 0) {
        ++n0;
      } else {
        ++n1;
      }
    }
    while (q--) {
      std::cin >> p >> x;
      s += x * (p == 0 ? n0 : n1);
      if (p == 0 && x % 2 == 1) {
        n1 += n0;
        n0 = 0;
      } else if (p == 1 && x % 2 == 1) {
        n0 += n1;
        n1 = 0;
      }
      std::cout << s << std::endl;
    }
  }
  return 0;
}