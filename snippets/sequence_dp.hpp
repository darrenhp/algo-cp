#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <string>
#include <string_view>
#include <vector>

namespace cp {

inline int lcs_length(std::string_view a, std::string_view b) {
  if (a.size() < b.size())
    a.swap(b);
  std::vector<int> f(b.size() + 1);
  for (char x : a) {
    int last = 0;
    for (int j = 1; j <= (int)b.size(); ++j) {
      int old = f[j];
      f[j] = x == b[j - 1] ? last + 1 : std::max(f[j], f[j - 1]);
      last = old;
    }
  }
  return f.back();
}
inline int edit_distance(std::string_view a, std::string_view b) {
  if (a.size() < b.size())
    a.swap(b);
  std::vector<int> f(b.size() + 1);
  std::iota(f.begin(), f.end(), 0);
  for (char x : a) {
    int last = f[0]++;
    for (int j = 1; j <= (int)b.size(); ++j) {
      int old = f[j];
      f[j] = std::min({last + (x != b[j - 1]), old + 1, f[j - 1] + 1});
      last = old;
    }
  }
  return f.back();
}

// 回溯得到任一最长公共子序列，O(nm) 空间。
inline std::string lcs(std::string_view a, std::string_view b) {
  int n = a.size(), m = b.size();
  std::vector<std::vector<int>> f(n + 1, std::vector<int>(m + 1));
  for (int i = 1; i <= n; ++i)
    for (int j = 1; j <= m; ++j)
      f[i][j] = a[i - 1] == b[j - 1] ? f[i - 1][j - 1] + 1
                                     : std::max(f[i - 1][j], f[i][j - 1]);
  std::string ans;
  while (n && m) {
    if (a[n - 1] == b[m - 1]) {
      ans += a[--n];
      --m;
    } else if (f[n - 1][m] >= f[n][m - 1])
      --n;
    else
      --m;
  }
  std::reverse(ans.begin(), ans.end());
  return ans;
}
// 带状 Levenshtein DP。超出 k 时返回 k+1。
inline int bounded_edit_distance(std::string_view a, std::string_view b,
                                 int k) {
  assert(k >= 0);
  if (a.size() < b.size())
    a.swap(b);
  int n = a.size(), m = b.size();
  if (n - m > k)
    return k + 1;
  if (k >= n)
    return edit_distance(a, b);
  const int inf = k + 1;
  // 对角线下标 d=j-i+k+1，0 和 2k+2 是哨兵。
  std::vector<int> f(2 * k + 3, inf), g = f;
  for (int j = 0; j <= std::min(k, m); ++j)
    f[j + k + 1] = j;
  for (int i = 1; i <= n; ++i) {
    std::fill(g.begin(), g.end(), inf);
    for (int j = std::max(0, i - k); j <= std::min(m, i + k); ++j) {
      int d = j - i + k + 1;
      g[d] = j == 0 ? i
                    : std::min({inf, f[d + 1] + 1, g[d - 1] + 1,
                                f[d] + (a[i - 1] != b[j - 1])});
    }
    f.swap(g);
  }
  return f[m - n + k + 1];
}

} // namespace cp
