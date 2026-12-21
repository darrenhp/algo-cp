#include "eertree.hpp"
#include <iostream>

int main() {
  std::string s;
  std::cin >> s;
  auto ans = cp::Eertree<>(s).characteristics();
  for (int k = 1; k <= (int)s.size(); ++k)
    std::cout << ans[k] << (k == (int)s.size() ? '\n' : ' ');
}
