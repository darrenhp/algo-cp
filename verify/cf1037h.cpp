#include "sam.hpp"
#include "range_successor.hpp"
#include <iostream>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::string s; std::cin >> s;
  int n = s.size(), q; std::cin >> q;
  samlib::suffix_automaton<> sam(n);
  auto ids = sam.insert(s);
  cp::RangeSuccessor index(sam, ids, samlib::endpos_tree(n, 36 * n));
  while (q--) {
    int l, r; std::string x; std::cin >> l >> r >> x;
    auto ans = index.next(l - 1, r, x);
    std::cout << (ans.empty() ? "-1" : ans) << '\n';
  }
}
