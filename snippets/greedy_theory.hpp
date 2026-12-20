#pragma once
#include <algorithm>
#include <bit>
#include <stdexcept>
#include <vector>

namespace cp {

// 小规模找反例。传入 ok[mask] 表示该子集是否可行，长度为 2^n。
// kind 为 None 表示通过。否则返回违反的公理和对应子集编号。
struct MatroidViolation {
  enum Kind { None, Empty, Hereditary, Augment } kind;

  int x, y;
};

inline MatroidViolation checkMatroid(const std::vector<char> &ok) {
  int m = ok.size();
  if (m <= 0 || (m & (m - 1)))
    throw std::invalid_argument("need 2^n flags");
  if (!ok[0])
    return {MatroidViolation::Empty, 0, 0};
  for (int x = 0; x < m; ++x) {
    if (!ok[x])
      continue;
    // 只需检查删掉一个元素，反复删除即可得到任意子集。
    for (int bit = 1; bit < m; bit *= 2) {
      if ((x & bit) && !ok[x ^ bit])
        return {MatroidViolation::Hereditary, x, x ^ bit};
    }
  }
  for (int x = 0; x < m; ++x) {
    if (!ok[x])
      continue;
    int addable = 0;
    for (int bit = 1; bit < m; bit *= 2) {
      if (!(x & bit) && ok[x | bit])
        addable |= bit;
    }
    for (int y = 0; y < m; ++y) {
      if (!ok[y] || std::popcount(unsigned(y)) <= std::popcount(unsigned(x)))
        continue;
      if (!(y & addable))
        return {MatroidViolation::Augment, x, y};
    }
  }
  return {MatroidViolation::None, 0, 0};
}

// 多态体的 Edmonds 贪心。rank(S) 归一化、单调、次模且非负整数。
// 输出每个坐标分得的数量，最大化非负单位价值的线性和。
template <class Rank>
std::vector<long long> polymatroidGreedy(const std::vector<long long> &w, Rank rank) {
  int n = w.size();
  std::vector<int> p(n);
  for (int i = 0; i < n; i++)
    p[i] = i;
  std::ranges::sort(p, [&](int i, int j) { return w[i] > w[j]; });
  std::vector<char> s(n);
  std::vector<long long> x(n);
  long long prev = 0;
  for (auto i : p) {
    if (w[i] < 0)
      break;
    s[i] = 1;
    long long now = rank(s);
    x[i] = now - prev;
    prev = now;
  }
  return x;
}

// p 个资源各可分给给定的一组项目。给出覆盖型次模秩函数。
struct CoverageRank {
  std::vector<std::vector<int>> eligible;

  long long operator()(const std::vector<char> &s) const {
    long long cnt = 0;
    for (const auto &options : eligible)
      for (int i : options)
        if (s[i]) {
          cnt++;
          break;
        }
    return cnt;
  }
};
} // namespace cp
