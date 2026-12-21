#include "linear_recurrence.hpp"
#include <iostream>
int main() {
  int n;
  std::cin >> n;
  std::vector<int> a(n);
  for (auto &x : a) std::cin >> x;
  auto c = cp::StringRecurrence<>::berlekamp_massey(a);
  std::cout << c.size() << '\n';
  for (int i = 0; i < (int)c.size(); ++i) std::cout << (i ? " " : "") << c[i];
  std::cout << '\n';
}
