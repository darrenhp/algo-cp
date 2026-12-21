#include "sam.hpp"
#include "document_index.hpp"
#include <iostream>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::string s; int m, q; std::cin >> s >> m;
  std::vector<std::string> docs(m);
  for (auto &d : docs) std::cin >> d;
  cp::DocumentIndex<> index(docs);
  index.scan(s);
  std::cin >> q;
  while (q--) {
    int l, r, a, b; std::cin >> l >> r >> a >> b;
    auto [id, count] = index.query(a - 1, b, l - 1, r);
    std::cout << id + 1 << ' ' << count << '\n';
  }
}
