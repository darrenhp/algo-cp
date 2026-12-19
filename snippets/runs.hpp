#pragma once
#include <algorithm>
#include <array>
#include <string_view>
#include <vector>

namespace cp {

// fwd / rev 分别是原串和反串的 LCP 索引，提供 .lcp(i,j)
// 返回 {左端点, 开右端点, 最小周期}
template <class Index>
std::vector<std::array<int, 3>> runs(std::string_view s, const Index &fwd, const Index &rev) {
  int n = s.size();
  std::vector<std::array<int, 3>> out;
  for (int inv = 0; inv < 2; ++inv) {
    std::vector<int> st;
    for (int i = n - 1; i >= 0; --i) {
      while (!st.empty()) {
        int j = st.back(), k = fwd.lcp(i, j);
        // 空后缀在两种字母序下都最小
        if (j + k == n || (((unsigned char)s[i + k] > (unsigned char)s[j + k]) != inv)) break;
        st.pop_back();
      }
      if (!st.empty()) {
        int j = st.back(), p = j - i, l = rev.lcp(n - i, n - j), r = fwd.lcp(i, j);
        if (l + r >= p) out.push_back({i - l, j + r, p});
      }
      st.push_back(i);
    }
  }
  std::sort(out.begin(), out.end());
  out.erase(std::unique(out.begin(), out.end()), out.end());
  return out;
}

// 输入去重的 runs。每个 (l,r,h) 表示所有起点 i ∈ [l,r) 的平方 s[i,i+2h)。
// h 是半长，不要求是最小周期。各组之间没有重复的 (i,h)。
template <class Visit>
void square_groups(const std::vector<std::array<int, 3>> &ranges, Visit visit) {
  for (auto [l, r, p] : ranges)
    for (int h = p; h <= (r-l)/2; h += p) visit(l, r-2*h+1, h);
}
inline long long count_squares(const std::vector<std::array<int, 3>> &ranges) {
  long long ans = 0;
  square_groups(ranges, [&](int l, int r, int) { ans += r-l; });
  return ans;
}

} // namespace cp
