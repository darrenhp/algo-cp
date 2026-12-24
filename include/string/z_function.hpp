#pragma once
#include <utility>
#include <algorithm>
#include <cassert>
#include <string_view>
#include <vector>

namespace cp {

template <class S> std::vector<int> z_function(const S &s) {
  int n = s.size();
  std::vector<int> z(n); if (n) z[0] = n;
  for (int i = 1, l = 0, r = 0; i < n; ++i) {
    if (i < r) z[i] = std::min(r - i, z[i - l]);
    while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
    if (i + z[i] > r) l = i, r = i + z[i];
  }
  return z;
}

// 由 P 的非空前缀切分文本。整数哨兵不与任何字节冲突。
inline int prefix_splits(std::string_view text, std::string_view p, int mod = 998244353) {
  assert(mod > 0);
  std::vector<int> a; a.reserve(p.size() + 1 + text.size());
  for (unsigned char c : p) a.push_back(c);
  a.push_back(256);
  for (unsigned char c : text) a.push_back(c);
  auto z = z_function(a);
  int n = text.size();
  std::vector<long long> diff(n + 2); diff[0] = 1; diff[1] = -1;
  long long f = 0;
  for (int i = 0; i <= n; ++i) {
    f = (f + diff[i]) % mod;
    if (f < 0) f += mod;
    if (i < n) {
      int len = z[p.size() + 1 + i];
      diff[i + 1] += f;
      diff[i + len + 1] -= f;
    }
  }
  return f;
}

// 所有正周期，包含串长。whole=true 时只保留能完整重复的周期，空串返回空。
template <class S> std::vector<int> periods(const S &s, bool whole = false) {
  auto z = z_function(s);
  int n = z.size();
  std::vector<int> ans;
  for (int d = 1; d <= n; ++d)
    if ((!whole || n % d == 0) && (d == n || z[d] >= n - d))
      ans.push_back(d);
  return ans;
}

// 用样本末尾重复最长的一段推测周期，并列取最短。只是外推假设，不能保证未来仍成立。
// 若无重复则整段循环。差分模式允许每个周期有固定增量。构造 O(n)，查询 O(1)。
template <class T> class PeriodicTail {
  std::vector<T> data;
  T delta{};
  int p = 1;

public:
  explicit PeriodicTail(std::vector<T> a, bool difference = false) : data(std::move(a)) {
    assert(!data.empty());
    int n = data.size();
    if (n == 1)
      return;
    auto v = data;
    if (difference) {
      for (int i = 0; i < n - 1; ++i)
        v[i] = data[i + 1] - data[i];
      v.pop_back();
    }
    std::ranges::reverse(v);
    auto z = z_function(v);
    p = v.size();
    for (int i = 1; i < int(z.size()); ++i)
      if (z[i] && (p == int(v.size()) || z[i] > z[p]))
        p = i;
    if (difference)
      delta = data.back() - data[n - 1 - p];
  }
  int period() const { return p; }
  // 下标从 0 开始，结果与中间乘积须可表示。
  T operator[](long long i) const {
    assert(i >= 0);
    long long n = data.size();
    if (i < n)
      return data[i];
    long long d = i - n;
    return data[n - p + d % p] + delta * (d / p + 1);
  }
};
} // namespace cp
