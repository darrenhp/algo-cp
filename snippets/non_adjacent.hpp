#pragma once
#include <algorithm>
#include <stdexcept>
#include <vector>
namespace cp {
using i64 = long long;
namespace valley {
using Wide = __int128;
// 每次抽走一个独立的边际费用。无穷大只作边界，不参与加减。
inline std::vector<Wide> costs(const std::vector<i64> &a, int sign) {
  const Wide inf = Wide(1) << 100;
  std::vector<Wide> s{inf}, out;
  auto push = [&](Wide r) {
    while (s.size() >= 2) {
      Wide x = s.back(), l = s[s.size() - 2];
      if (l <= x || x > r)
        break;
      out.push_back(x);
      s.resize(s.size() - 2);
      r = (l == inf || r == inf) ? inf : l + r - x;
    }
    s.push_back(r);
  };
  for (auto x : a)
    push(Wide(sign) * x);
  push(inf);
  return out;
}
inline Wide take(const std::vector<i64> &a, int m, int sign) {
  if (m < 0 || (size_t)m > (a.size() + 1) / 2)
    throw std::invalid_argument("infeasible M");
  auto v = costs(a, sign);
  if ((size_t)m < v.size())
    std::nth_element(v.begin(), v.begin() + m, v.end());
  Wide ans = 0;
  for (int i = 0; i < m; ++i)
    ans += v[i];
  return sign * ans;
}
} // namespace valley
// 恰选 m 个，返回值须能用 long long 表示。
inline i64 minMNonAdjacentSum(const std::vector<i64> &a, int m) {
  return valley::take(a, m, 1);
}
inline i64 maxMNonAdjacentSum(const std::vector<i64> &a, int m) {
  return valley::take(a, m, -1);
}
// 至多 m 个，允许空集。
inline i64 plantLine(const std::vector<i64> &a, int m) {
  auto v = valley::costs(a, -1);
  std::sort(v.begin(), v.end());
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
  return std::max(valley::take({a.begin() + 1, a.end()}, m, -1),
                  valley::take({a.begin(), a.end() - 1}, m, -1));
}
} // namespace cp
