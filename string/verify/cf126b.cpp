#include "border_tree.hpp"
#include <iostream>
#include <string>

int main() {
  std::string s;
  std::cin >> s;
  int k = cp::BorderTree(s).frequent_border(3);
  std::cout << (k ? s.substr(0, k) : "Just a legend") << '\n';
}
