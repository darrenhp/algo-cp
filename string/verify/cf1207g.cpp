#include "aho_corasick.hpp"
#include "fail_index.hpp"
#include <iostream>
#include <string>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n, q; std::cin >> n;
  std::vector<int> parent(n + 1);
  std::string label(n + 1, ' ');
  for (int i = 1; i <= n; ++i) {
    int type; std::cin >> type;
    if (type == 2) std::cin >> parent[i];
    std::cin >> label[i];
  }
  cp::AhoCorasick<> ac;
  std::cin >> q;
  std::vector<std::pair<int, int>> queries(q);
  for (auto &[v, id] : queries) {
    std::string s; std::cin >> v >> s;
    id = ac.insert(s);
  }
  ac.build();
  for (int x : cp::version_counts(ac, parent, label, queries)) std::cout << x << '\n';
}
