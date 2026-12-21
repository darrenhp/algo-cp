#include "eertree.hpp"
#include "paired_palindrome.hpp"
#include <iostream>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::string s; std::cin >> s;
  std::cout << cp::PairedPalindrome<cp::Eertree<>>::count_mirrored(s) << '\n';
}
