#include "eertree.hpp"
#include <iostream>

int main() {
  std::ios::sync_with_stdio(false);
  std::string s; std::cin >> s;
  cp::Eertree<> a; a.reserve(s.size());
  std::vector<int> last;
  for (char c : s) last.push_back(a.push(c) - 1);
  std::vector<int> parent(a.size());
  for (int v = 0; v < a.size(); ++v)
    for (int u : a.t[v].next) if (u) parent[u] = v;
  std::cout << a.size() - 2 << '\n';
  for (int v = 2; v < a.size(); ++v) std::cout << parent[v] - 1 << ' ' << a.t[v].link - 1 << '\n';
  for (int i = 0; i < (int)s.size(); ++i) std::cout << last[i] << (i + 1 == (int)s.size() ? '\n' : ' ');
}
