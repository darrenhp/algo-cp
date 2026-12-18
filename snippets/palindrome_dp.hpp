#pragma once
#include <algorithm>
#include <cassert>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace cp {
// 返回最少插入次数和所有最优方案中字典序最小的回文。
inline std::pair<int, std::string> complete_palindrome(std::string_view s) {
  int n = s.size();
  if (!n)
    return {0, {}};
  std::vector<std::vector<int>> f(n, std::vector<int>(n));
  for (int l = n - 1; l >= 0; --l)
    for (int r = l + 1; r < n; ++r)
      f[l][r] = s[l] == s[r] ? f[l + 1][r - 1]
                             : 1 + std::min(f[l + 1][r], f[l][r - 1]);
  std::string ans(n + f[0][n - 1], ' ');
  int l = 0, r = n - 1;
  for (int i = 0; l <= r; ++i) {
    char c;
    if (s[l] == s[r]) {
      c = s[l++];
      --r;
    } else if (f[l + 1][r] < f[l][r - 1] ||
               (f[l + 1][r] == f[l][r - 1] &&
                (unsigned char)s[l] < (unsigned char)s[r]))
      c = s[l++];
    else
      c = s[r--];
    ans[i] = ans[ans.size() - 1 - i] = c;
  }
  return {f[0][n - 1], ans};
}
// 三角表。每段按出现位置计数，查询区间 [l,r)。
struct PalindromeCounts {
  std::vector<std::vector<long long>> f;
  explicit PalindromeCounts(std::string_view s) : f(s.size() + 1) {
    int n = s.size();
    std::vector<char> pal(n + 1, true);
    f[n] = {0};
    for (int l = n - 1; l >= 0; --l) {
      f[l].resize(n - l + 1);
      f[l][1] = 1;
      for (int len = n - l; len >= 2; --len)
        pal[len] = s[l] == s[l + len - 1] && pal[len - 2];
      for (int len = 2; len <= n - l; ++len)
        f[l][len] =
            f[l][len - 1] + f[l + 1][len - 1] - f[l + 1][len - 2] + pal[len];
    }
  }
  long long count(int l, int r) const {
    assert(0 <= l && l <= r && r < (int)f.size());
    return f[l][r - l];
  }
};
} // namespace cp
