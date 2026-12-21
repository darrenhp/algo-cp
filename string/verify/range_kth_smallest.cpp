#include "wavelet_matrix.hpp"
#include <iostream>
int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int n, q;
  std::cin >> n >> q;
  std::vector<int> a(n);
  for (int &x : a) std::cin >> x;
  cp::StringWaveletMatrix w(a);
  while (q--) {
    int l, r, x;
    std::cin >> l >> r >> x;
#ifdef FREQUENCY
    std::cout << w.range_freq(l, r, x, x + 1LL) << '\n';
#else
    std::cout << w.kth(l, r, x) << '\n';
#endif
  }
}
