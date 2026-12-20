#pragma once
#include <algorithm>
#include <ranges>
#include <stdexcept>
#include <vector>

namespace cp {

using i64 = long long;
using NonAdjacentWide = __int128;

// 每次抽走一个独立的边际费用。无穷大只作边界，不参与加减。
inline std::vector<NonAdjacentWide> nonAdjacentCosts(const std::vector<i64> &a,
                                                     int sign) {
  const NonAdjacentWide inf = NonAdjacentWide(1) << 100;
  std::vector<NonAdjacentWide> stack{inf}, costs;
  auto push = [&](NonAdjacentWide right) {
    while (stack.size() >= 2) {
      NonAdjacentWide valley = stack.back(), left = stack[stack.size() - 2];
      if (left <= valley || valley > right)
        break;
      costs.push_back(valley);
      stack.resize(stack.size() - 2);
      right = (left == inf || right == inf) ? inf : left + right - valley;
    }
    stack.push_back(right);
  };
  for (auto value : a)
    push(NonAdjacentWide(sign) * value);
  push(inf);
  return costs;
}

inline NonAdjacentWide nonAdjacentSum(const std::vector<i64> &a, int m, int sign) {
  if (m < 0 || (size_t)m > (a.size() + 1) / 2)
    throw std::invalid_argument("infeasible M");
  auto costs = nonAdjacentCosts(a, sign);
  if ((size_t)m < costs.size())
    std::ranges::nth_element(costs, costs.begin() + m);
  NonAdjacentWide ans = 0;
  for (auto cost : costs | std::views::take(m))
    ans += cost;
  return sign * ans;
}

// 恰选 m 个，返回值须能用 long long 表示。
inline i64 minMNonAdjacentSum(const std::vector<i64> &a, int m) {
  return nonAdjacentSum(a, m, 1);
}

inline i64 maxMNonAdjacentSum(const std::vector<i64> &a, int m) {
  return nonAdjacentSum(a, m, -1);
}

// 至多 m 个，允许空集。
inline i64 plantLine(const std::vector<i64> &a, int m) {
  auto v = nonAdjacentCosts(a, -1);
  std::ranges::sort(v);
  __int128 ans = 0;
  for (int i = 0; i < m && i < (int)v.size() && v[i] < 0; ++i)
    ans -= v[i];
  return ans;
}

// 环上恰选，n=1 时允许选唯一位置。
inline i64 plantCycle(const std::vector<i64> &a, int m) {
  if (a.size() < 2)
    return maxMNonAdjacentSum(a, m);
  if (m < 0 || (size_t)m > a.size() / 2)
    throw std::invalid_argument("infeasible M");
  return std::max(nonAdjacentSum({a.begin() + 1, a.end()}, m, -1),
                  nonAdjacentSum({a.begin(), a.end() - 1}, m, -1));
}
} // namespace cp
