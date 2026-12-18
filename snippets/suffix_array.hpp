#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

struct SuffixArray {
  int n;
  std::vector<int> sa, rank, height;
  std::vector<std::vector<int>> st;
  explicit SuffixArray(std::string_view s, bool rmq = false)
      : n(s.size()), sa(n), rank(n), height(n) {
    // 末尾追加唯一最小字符，将后缀排序转成循环移位排序
    int m = n + 1;
    std::vector<int> p(m), q(m), c(m), d(m), cnt(std::max(m, 257));
    for (int i = 0; i < n; ++i)
      c[i] = 1 + (unsigned char)s[i];
    std::iota(q.begin(), q.end(), 0);
    auto sort_first = [&]() {
      std::fill(cnt.begin(), cnt.end(), 0);
      for (int x : c)
        ++cnt[x];
      std::partial_sum(cnt.begin(), cnt.end(), cnt.begin());
      for (int i = m - 1; i >= 0; --i)
        p[--cnt[c[q[i]]]] = q[i];
    };
    sort_first();
    for (int k = 1; k < m; k *= 2) {
      for (int i = 0; i < m; ++i)
        q[i] = (p[i] + m - k) % m;
      sort_first();
      d[p[0]] = 0;
      for (int i = 1; i < m; ++i) {
        int a = p[i - 1], b = p[i];
        d[b] = d[a] + (c[a] != c[b] || c[(a + k) % m] != c[(b + k) % m]);
      }
      c.swap(d);
      if (c[p.back()] == n)
        break;
    }
    for (int i = 0; i < n; ++i)
      rank[sa[i] = p[i + 1]] = i;
    for (int i = 0, k = 0; i < n; ++i) {
      if (!rank[i]) {
        k = 0;
        continue;
      }
      int j = sa[rank[i] - 1];
      while (i + k < n && j + k < n && s[i + k] == s[j + k])
        ++k;
      height[rank[i]] = k;
      if (k)
        --k;
    }
    if (rmq)
      build_rmq();
  }
  void build_rmq() {
    st = {height};
    for (int k = 1; 2 * k <= n; k *= 2) {
      std::vector<int> v(n - 2 * k + 1);
      for (int i = 0; i < (int)v.size(); ++i)
        v[i] = std::min(st.back()[i], st.back()[i + k]);
      st.push_back(std::move(v));
    }
  }
  // 允许空后缀 n。查询前需建立 RMQ。
  int lcp(int i, int j) const {
    assert(!st.empty() && 0 <= i && i <= n && 0 <= j && j <= n);
    if (i == j)
      return n - i;
    if (i == n || j == n)
      return 0;
    int l = rank[i], r = rank[j];
    if (l > r)
      std::swap(l, r);
    int k = 31 - __builtin_clz(r - l);
    return std::min(st[k][l + 1], st[k][r + 1 - (1 << k)]);
  }
  long long distinct() const {
    return 1LL * n * (n + 1) / 2 -
           std::accumulate(height.begin(), height.end(), 0LL);
  }

  // 返回所有以 s[l,r) 为前缀的后缀排名区间。先建 RMQ。
  std::pair<int, int> interval(int l, int r) const {
    assert(!st.empty() && 0 <= l && l < r && r <= n);
    int lo = -1, hi = rank[l];
    while (hi - lo > 1) {
      int x = (lo + hi) / 2;
      if (lcp(sa[x], l) >= r - l)
        hi = x;
      else
        lo = x;
    }
    int first = hi;
    lo = rank[l];
    hi = n;
    while (hi - lo > 1) {
      int x = (lo + hi) / 2;
      if (lcp(sa[x], l) >= r - l)
        lo = x;
      else
        hi = x;
    }
    return {first, hi};
  }
};

} // namespace cp
