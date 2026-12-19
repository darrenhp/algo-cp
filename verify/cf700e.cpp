#include "sam.hpp"
#include "range_successor.hpp"
#include <iostream>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n; std::string s; std::cin >> n >> s;
  cp::suffix_automaton<> sam(n);
  auto ids = sam.insert(s);
  cp::EndposIndex index(sam, ids, cp::endpos_tree(n, 38 * n));
  std::cout << index.repetition_chain().size() << '\n';
}
