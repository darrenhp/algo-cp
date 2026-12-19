#include "lyndon.hpp"
#include <iostream>
int main() {
  std::ios::sync_with_stdio(false);
  std::string s; std::cin >> s;
  std::cout << 0;
  for (auto [l, r] : cp::lyndon(s)) std::cout << ' ' << r;
  std::cout << '\n';
}
