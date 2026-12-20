#pragma once
#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>
namespace cp {
using Job = std::pair<long long, long long>;
// (耗时,权重)，耗时正，权重非负，返回下标
inline std::vector<int> smith(const std::vector<Job> &a) {
  std::vector<int> p(a.size());
  std::iota(p.begin(), p.end(), 0);
  std::sort(p.begin(), p.end(), [&](int i, int j) {
    return (__int128)a[i].first * a[j].second <
           (__int128)a[j].first * a[i].second;
  });
  return p;
}
// (第一台耗时,第二台耗时)，两台同序
inline std::vector<int> johnson(const std::vector<Job> &a) {
  std::vector<int> p(a.size());
  std::iota(p.begin(), p.end(), 0);
  std::sort(p.begin(), p.end(), [&](int i, int j) {
    auto [x, y] = a[i];
    auto [u, v] = a[j];
    if ((x <= y) != (u <= v))
      return x <= y;
    return x <= y ? x < u : y > v;
  });
  return p;
}
// (消耗,返还)，非负，执行前必须付得起。求最少初始资源。
inline long long capital(std::vector<Job> a) {
  std::sort(a.begin(), a.end(), [](Job i, Job j) {
    auto [x, y] = i;
    auto [u, v] = j;
    if ((x <= y) != (u <= v))
      return x <= y;
    return x <= y ? x < u : y > v;
  });
  long long bal = 0, need = 0;
  for (auto [x, y] : a) {
    need = std::max(need, x - bal);
    bal += y - x;
  }
  return need;
}
} // namespace cp
