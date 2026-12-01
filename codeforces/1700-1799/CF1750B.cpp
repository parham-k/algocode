#include <iostream>
#include <regex>
#include <string>

#define ULL unsigned long long

inline ULL get_biggest_span(const std::string& s, std::string c) {
  std::regex p("(" + c + "+)");
  auto itr_begin = std::sregex_iterator(s.begin(), s.end(), p);
  auto itr_end = std::sregex_iterator();
  ULL ans = 0;
  for (auto i = itr_begin; i != itr_end; i++) {
    std::string ss = (*i).str();
    ans = std::max(ans, (ULL)ss.size());
  }
  return ans;
}

inline ULL get_cost(const std::string& s) {
  ULL n0 = 0, n1 = 0;
  for (const auto c : s) {
    if (c == '0') {
      ++n0;
    } else {
      ++n1;
    }
  }
  return n0 * n1;
}

int main() {
  int T, n;
  std::cin >> T;
  while (T--) {
    std::cin >> n;
    std::string s;
    std::cin >> s;
    ULL c = get_cost(s);
    ULL c0 = get_biggest_span(s, "0");
    ULL c1 = get_biggest_span(s, "1");
    ULL ans = std::max(std::max(c0 * c0, c1 * c1), c);
    std::cout << ans << std::endl;
  }
  return 0;
}