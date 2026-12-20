#include "border_tree.hpp"
#include <iostream>
#include <string>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::string s;
  std::cin >> s;
  std::cout << cp::BorderTree(s).shortest_covers().back() << '\n';
}
