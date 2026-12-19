#include "manacher.hpp"
#include <iostream>
#include <string>
int main() {
  std::ios::sync_with_stdio(false);
  std::string s; std::cin >> s;
  auto lengths = cp::Manacher(s).lengths();
  for (int i = 0; i < (int)lengths.size(); ++i) std::cout << (i ? " " : "") << lengths[i];
  std::cout << '\n';
}
