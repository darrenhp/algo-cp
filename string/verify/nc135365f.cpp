#include "border_tree.hpp"
#include "kmp_dfa.hpp"
#include <iostream>
#include <string>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int cases;
  std::cin >> cases;
  while (cases--) {
    int n;
    std::string p, a, b;
    std::cin >> n >> p;
    cp::KmpChoiceDP dp(cp::KmpDfa<>(p), cp::BorderTree(p).depth);
    while (n--) {
      std::cin >> a >> b;
      dp.push({a, b});
    }
    auto [score, ways] = dp.best();
    std::cout << score << ' ' << ways << '\n';
  }
}
