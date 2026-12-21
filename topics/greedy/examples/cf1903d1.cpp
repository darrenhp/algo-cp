#include "../../../include/greedy/bit_greedy.hpp"
#include <iostream>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n, q;
  std::cin >> n >> q;
  std::vector<cp::BitWord> a(n);
  for (auto &x : a)
    std::cin >> x;
  while (q--) {
    cp::BitWord k;
    std::cin >> k;
    std::cout << cp::andByIncrements(a, k) << '\n';
  }
}
