#include "../../../include/greedy/intersection.hpp"
#include "../../../include/greedy/matroid.hpp"
#include <iostream>

// n 种候选，c 个颜色，随后 n 行为 0 起颜色、向量、权值。
// 优先最大化所选数量，其次最大化权值。
int main() {
  int n, c;
  if (!(std::cin >> n >> c))
    return 0;
  cp::GreedyPartitionMatroid colors{std::vector<int>(n), std::vector<int>(c, 1)};
  cp::BinaryMatroid vectors{std::vector<unsigned long long>(n)};
  std::vector<long long> w(n);
  for (int i = 0; i < n; i++)
    std::cin >> colors.group[i] >> vectors.a[i] >> w[i];
  auto history = cp::weightedIntersection(w, colors, vectors);
  long long sum = 0;
  for (int i = 0; i < n; i++)
    if (history.back()[i])
      sum += w[i];
  std::cout << history.size() - 1 << ' ' << sum << '\n';
}
