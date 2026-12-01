#include <iostream>
#include <vector>

int main() {
  int T, n;
  std::cin >> T;
  while (T--) {
    std::cin >> n;
    int* a = new int[n];
    int s_a = 0;
    for (int i = 0; i < n; i++) {
      std::cin >> a[i];
      s_a += a[i];
    }
    if (abs(s_a) % 2 == 1) {
      std::cout << -1 << std::endl;
      continue;
    }
    std::vector<std::pair<int, int> > ans;
    for (int i = 0; i < n; i += 2) {
      if (a[i] == a[i + 1]) {
        ans.push_back(std::make_pair(i, i + 1));
      } else {
        ans.push_back(std::make_pair(i, i));
        ans.push_back(std::make_pair(i + 1, i + 1));
      }
    }
    std::cout << ans.size() << std::endl;
    for (const auto& rng : ans) {
      std::cout << rng.first + 1 << " " << rng.second + 1 << std::endl;
    }
  }
  return 0;
}