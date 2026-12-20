#pragma once
#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>
namespace cp {
// 每场胜、平、负的得分分别为 1、0、-1。两队人数相等。
inline int horseRace(std::vector<int> a, std::vector<int> b) {
  std::sort(a.begin(), a.end());
  std::sort(b.begin(), b.end());
  int i = 0, j = 0, x = (int)a.size() - 1, y = x, score = 0;
  while (i <= x) {
    if (a[x] > b[y]) {
      ++score;
      --x;
      --y;
    } else if (a[i] > b[j]) {
      ++score;
      ++i;
      ++j;
    } else {
      score -= a[i] < b[y];
      ++i;
      --y;
    }
  }
  return score;
}
// 正整数 (左手,右手)，不传国王，只返回大臣的最优顺序。
inline std::vector<int>
kingOrder(const std::vector<std::pair<long long, long long>> &a) {
  std::vector<int> p(a.size());
  std::iota(p.begin(), p.end(), 0);
  std::sort(p.begin(), p.end(), [&](int i, int j) {
    return (__int128)a[i].first * a[i].second <
           (__int128)a[j].first * a[j].second;
  });
  return p;
}
// 给定非负库存。原有的三份可拆给左边一份、左二两份，收到的不能再次分出。
inline long long balancedHeaps(const std::vector<long long> &a) {
  if (a.empty())
    return 0;
  long long l = 0, r = *std::max_element(a.begin(), a.end());
  auto can = [&](long long h) {
    auto b = a;
    for (int i = (int)b.size() - 1; i >= 2; i--) {
      if (b[i] < h)
        return false;
      auto d = std::min(a[i], b[i] - h) / 3;
      b[i] -= 3 * d;
      b[i - 1] += d;
      b[i - 2] += 2 * d;
    }
    return *std::min_element(b.begin(), b.end()) >= h;
  };
  while (l < r) {
    auto m = r - (r - l) / 2;
    if (can(m))
      l = m;
    else
      r = m - 1;
  }
  return l;
}
} // namespace cp
