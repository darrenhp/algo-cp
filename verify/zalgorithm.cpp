#include "z_function.hpp"
#include <iostream>
#include <string>
int main() {
  std::ios::sync_with_stdio(false);
  std::string s; std::cin >> s;
  auto z = cp::z_function(s);
  for (int i = 0; i < (int)s.size(); ++i) std::cout << (i ? " " : "") << z[i];
  std::cout << '\n';
}
