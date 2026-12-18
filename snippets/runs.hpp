#pragma once
#include <algorithm>
#include <array>
#include <string_view>
#include <vector>

namespace cp {

// fwd / rev 分别是原串和反串的 LCP 索引，提供 .lcp(i,j)
// 返回 {左端点, 开右端点, 最小周期}
template <class Index>
std::vector<std::array<int, 3>> runs(std::string_view s, const Index &fwd,
                                     const Index &rev) {
  int n = s.size();
  std::vector<std::array<int, 3>> out;
  for (int inv = 0; inv < 2; ++inv) {
    std::vector<int> st;
    for (int i = n - 1; i >= 0; --i) {
      while (!st.empty()) {
        int j = st.back(), k = fwd.lcp(i, j);
        // 空后缀在两种字母序下都最小
        if (j + k == n ||
            (((unsigned char)s[i + k] > (unsigned char)s[j + k]) != inv))
          break;
        st.pop_back();
      }
      if (!st.empty()) {
        int j = st.back(), p = j - i, l = rev.lcp(n - i, n - j),
            r = fwd.lcp(i, j);
        if (l + r >= p)
          out.push_back({i - l, j + r, p});
      }
      st.push_back(i);
    }
  }
  std::sort(out.begin(), out.end());
  out.erase(std::unique(out.begin(), out.end()), out.end());
  return out;
}

} // namespace cp
