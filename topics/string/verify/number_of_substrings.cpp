#include "sam.hpp"
#include <iostream>

int main() {
  std::ios::sync_with_stdio(false);
  std::string s; std::cin >> s;
  cp::SuffixAutomaton<> a(s.size());
  a.insert(s);
  std::cout << a.distinct() << '\n';
}
