#include "bidirectional_lce.hpp"
#include "runs.hpp"
#include "suffix_array.hpp"
#include <iostream>
#include <string>
int main() {
  std::ios::sync_with_stdio(false);
  std::string s; std::cin >> s;
  cp::BidirectionalLCE<cp::SA> index(s);
  auto runs = cp::runs(s, index.fwd, index.rev);
  for (auto &x : runs) x = {x[2], x[0], x[1]};
  std::sort(runs.begin(), runs.end());
  std::cout << runs.size() << '\n';
  for (auto [p, l, r] : runs) std::cout << p << ' ' << l << ' ' << r << '\n';
}
