#pragma once
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// 重排 b，最大化所有 a[i] xor b[i] 的按位与。输入等长非空。
// 保留已确定高位的配对组，每轮只在组内重排。
inline unsigned long long pairedAnd(std::vector<unsigned long long> a,
                                    std::vector<unsigned long long> b) {
  if (a.empty() || a.size() != b.size())
    throw std::invalid_argument("bad sizes");
  std::vector<std::pair<int, int>> groups{{0, (int)a.size()}};
  unsigned long long ans = 0;
  for (int i = 63; i >= 0; i--) {
    auto one = [i](auto x) { return (x >> i) & 1; };
    auto zero = [&](auto x) { return !one(x); };
    std::vector<std::pair<int, int>> next;
    bool ok = true;
    for (auto [l, r] : groups) {
      int m = std::partition(a.begin() + l, a.begin() + r, one) - a.begin();
      int t = std::partition(b.begin() + l, b.begin() + r, zero) - b.begin();
      if (m != t) {
        ok = false;
        break;
      }
      if (l < m)
        next.emplace_back(l, m);
      if (m < r)
        next.emplace_back(m, r);
    }
    // 失败时组内次序已经改变，但每个旧组的元素集合不变。
    if (ok) {
      ans |= 1ULL << i;
      groups.swap(next);
    }
  }
  return ans;
}
} // namespace cp
