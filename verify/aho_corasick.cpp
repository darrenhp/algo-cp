#ifdef SPARSE
#include "sparse_ac.hpp"
#else
#include "aho_corasick.hpp"
#endif
#include <iostream>
#include <string>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n; std::cin >> n;
#ifdef SPARSE
  cp::SparseAC<char> a;
#else
  cp::AhoCorasick<> a;
#endif
  std::vector<int> id(n);
  for (int &v : id) {
    std::string s; std::cin >> s;
    v = a.insert(s);
  }
  std::vector<int> parent(a.size());
  for (int v = 0; v < a.size(); ++v)
#ifdef SPARSE
    for (auto [c, u] : a.t[v].child) parent[u] = v;
#else
    for (int u : a.t[v].go) if (u) parent[u] = v;
#endif
  a.build();
  std::cout << a.size() << '\n';
  for (int v = 1; v < a.size(); ++v) std::cout << parent[v] << ' ' << a.t[v].fail << '\n';
  for (int i = 0; i < n; ++i) std::cout << id[i] << (i + 1 == n ? '\n' : ' ');
}
