#pragma once
#include <cassert>
#include <vector>

namespace cp {

// 返回循环序列，符号为 0..k-1。输出大小为 k^n。
inline std::vector<int> de_bruijn(int k, int n) {
  assert(k >= 1 && n >= 1);
  if (k == 1)
    return {0};
  std::vector<int> a(n + 1), out;
  auto dfs = [&](auto &&self, int i, int p) -> void {
    if (i > n) {
      if (n % p == 0)
        out.insert(out.end(), a.begin() + 1, a.begin() + 1 + p);
      return;
    }
    a[i] = a[i - p];
    self(self, i + 1, p);
    for (int x = a[i - p] + 1; x < k; ++x) {
      a[i] = x;
      self(self, i + 1, i);
    }
  };
  dfs(dfs, 1, 1);
  return out;
}

} // namespace cp
