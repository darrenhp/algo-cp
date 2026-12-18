#pragma once
#include <algorithm>
#include <cassert>
#include <string_view>
#include <vector>

namespace cp {

struct Manacher {
  std::vector<int> odd, even;
  explicit Manacher(std::string_view s) : odd(s.size()), even(s.size()) {
    int n = s.size();
    for (int b : {0, 1}) {
      auto &d = b ? even : odd;
      for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = i > r ? 1 - b : std::min(d[l + r - i + b], r - i + 1);
        while (i - k - b >= 0 && i + k < n && s[i - k - b] == s[i + k])
          ++k;
        d[i] = k;
        if (i + k - 1 > r)
          l = i - k + 1 - b, r = i + k - 1;
      }
    }
  }
  bool is_pal(int l, int r) const {
    assert(0 <= l && l <= r && r <= (int)odd.size());
    int m = (l + r) / 2;
    return l == r || ((r - l) % 2 ? odd[m] : even[m]) >= r - m;
  }

  // O(n²) 基线，支持按区间任意定价。relax(l,r,dp[l],dp[r])。
  template <class T, class Relax>
  std::vector<T> partition_dp(T empty, T zero, Relax relax) const {
    std::vector<T> f(odd.size() + 1, zero);
    f[0] = empty;
    for (int r = 1; r < (int)f.size(); ++r)
      for (int l = 0; l < r; ++l)
        if (is_pal(l, r))
          relax(l, r, f[l], f[r]);
    return f;
  }
};

} // namespace cp
