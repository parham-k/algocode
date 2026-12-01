#include <iostream>
#include <unordered_map>

inline bool is_valid(const std::string& s, int* a, int n) {
  std::unordered_map<int, int> m;
  for (int i = 0; i < n; i++) {
    if (m.find(a[i]) != m.end() && m[a[i]] != s[i]) {
      return false;
    }
    m[a[i]] = s[i];
  }
  return true;
}

int main() {
  int T, n;
  std::cin >> T;
  while (T--) {
    std::cin >> n;
    int* a = new int[n];
    for (int i = 0; i < n; i++) {
      std::cin >> a[i];
    }
    std::string s;
    std::cin >> s;
    std::cout << (is_valid(s, a, n) ? "YES" : "NO") << std::endl;
  }
}