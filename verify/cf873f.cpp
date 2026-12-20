#include "suffix_array.hpp"
#include "suffix_tree.hpp"
#include <iostream>
#include <string>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n;
  std::string s, mask;
  std::cin >> n >> s >> mask;
  std::ranges::reverse(s);
  std::vector<int> weight(n);
  for (int i = 0; i < n; ++i) weight[i] = mask[n-1-i] == '0';
  auto a = cp::SA::sais(s);
  cp::SuffixTree tree(a.sa, a.height);
  std::cout << tree.max_weighted_product(weight) << '\n';
}
