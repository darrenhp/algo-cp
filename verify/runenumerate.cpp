#include "runs.hpp"
#include "suffix_array.hpp"
#include <iostream>
#include <string>
int main() {
  std::ios::sync_with_stdio(false);
  std::string s; std::cin >> s;
  auto a = cp::SuffixArray::sais(s, true);
  auto b = cp::SuffixArray::sais(std::string(s.rbegin(), s.rend()), true);
  auto runs = cp::runs(s, a, b);
  for (auto &x : runs) x = {x[2], x[0], x[1]};
  std::sort(runs.begin(), runs.end());
  std::cout << runs.size() << '\n';
  for (auto [p, l, r] : runs) std::cout << p << ' ' << l << ' ' << r << '\n';
}
