#include "suffix_array.hpp"
#include <iostream>
#include <string>

int main() {
  std::ios::sync_with_stdio(false);
  std::string s; std::cin >> s;
  auto a = cp::SuffixArray::sais(s);
  for (int i = 0; i < a.size(); ++i) std::cout << a.sa[i] << (i + 1 == a.size() ? '\n' : ' ');
}
