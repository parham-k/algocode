#include <iostream>
#include <unordered_map>

int main() {
  int T, n, c, x, ans;
  std::cin >> T;
  while (T--) {
    ans = 0;
    std::cin >> n >> c;
    std::unordered_map<int, int> a;
    for (int i = 0; i < n; i++) {
      std::cin >> x;
      ++a[x];
    }
    for (auto& o : a) {
      ans += std::min(o.second, c);
    }
    std::cout << ans << std::endl;
  }
}