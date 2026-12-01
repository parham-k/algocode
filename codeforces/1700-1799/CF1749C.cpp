#include <algorithm>
#include <iostream>
#include <vector>

inline bool check(int* a, int n, int k) {
  std::vector<int> v(a, a + n);
  for (int i = 1; i <= k; i++) {
    std::sort(v.begin(), v.end());
    int r = -1;
    for (int j = 0; j < v.size(); j++) {
      if (v[j] <= k - i + 1) {
        r = j;
      }
    }
    if (r == -1) {
      return false;
    }
    v.erase(v.begin() + r);
    if (v.size() == 0) {
      return true;
    }
    v[0] += k - i + 1;
  }
  return true;
}

int main() {
  int T;
  std::cin >> T;
  while (T--) {
    int n;
    std::cin >> n;
    int* a = new int[n];
    for (int i = 0; i < n; i++) {
      std::cin >> a[i];
    }
    int ans = 0;
    for (int k = 1; k <= n; k++) {
      if (check(a, n, k)) {
        ans = k;
      }
    }
    std::cout << ans << std::endl;
  }
  return 0;
}