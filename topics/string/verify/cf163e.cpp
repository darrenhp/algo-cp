#include "aho_corasick.hpp"
#include "fail_index.hpp"
#include <iostream>
#include <string>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int q, k; std::cin >> q >> k;
  cp::AhoCorasick<> ac;
  std::vector<int> end(k + 1), active(k + 1, 1);
  std::string s;
  {
    std::vector<std::string> words(k);
    int total = 0;
    for (auto &w : words) {
      std::cin >> w;
      total += w.size();
    }
    ac.reserve(total);
    for (int i = 1; i <= k; ++i) end[i] = ac.insert(words[i - 1]);
  }
  ac.build();
  cp::ActivePatterns index(ac);
  for (int i = 1; i <= k; ++i) index.add(end[i], 1);
  while (q--) {
    char op; std::cin >> op;
    if (op == '?') {
      std::cin >> s;
      long long ans = 0;
      ac.scan(s, [&](int v) { ans += index.query(v); });
      std::cout << ans << '\n';
    } else {
      int i; std::cin >> i;
      int on = op == '+';
      if (active[i] != on) index.add(end[i], on - active[i]);
      active[i] = on;
    }
  }
}
