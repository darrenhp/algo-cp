#pragma once
#include <algorithm>
#include <cassert>
#include <string_view>
#include <vector>

namespace cp {

template <class S> std::vector<int> z_function(const S &s) {
  int n = s.size();
  std::vector<int> z(n);
  if (n)
    z[0] = n;
  for (int i = 1, l = 0, r = 0; i < n; ++i) {
    if (i < r)
      z[i] = std::min(r - i, z[i - l]);
    while (i + z[i] < n && s[z[i]] == s[i + z[i]])
      ++z[i];
    if (i + z[i] > r)
      l = i, r = i + z[i];
  }
  return z;
}

// 由 P 的非空前缀切分文本。整数哨兵不与任何字节冲突。
inline int prefix_splits(std::string_view text, std::string_view p,
                         int mod = 998244353) {
  assert(mod > 0);
  std::vector<int> a;
  for (unsigned char c : p)
    a.push_back(c);
  a.push_back(256);
  for (unsigned char c : text)
    a.push_back(c);
  auto z = z_function(a);
  int n = text.size();
  std::vector<long long> diff(n + 2);
  diff[0] = 1;
  diff[1] = -1;
  long long f = 0;
  for (int i = 0; i <= n; ++i) {
    f = (f + diff[i]) % mod;
    if (f < 0)
      f += mod;
    if (i < n) {
      int len = z[p.size() + 1 + i];
      diff[i + 1] += f;
      diff[i + len + 1] -= f;
    }
  }
  return f;
}

} // namespace cp
