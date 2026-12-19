#include "eertree.hpp"
#include "paired_palindrome.hpp"
#include <iostream>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::string s, t; std::cin >> s >> t;
  auto ans = cp::PairedPalindrome<cp::Eertree<>>::reversals(s, t);
  if (!ans) {
    std::cout << -1 << '\n';
    return 0;
  }
  std::cout << ans->size() << '\n';
  for (auto [l, r] : *ans) std::cout << l + 1 << ' ' << r << '\n';
}
