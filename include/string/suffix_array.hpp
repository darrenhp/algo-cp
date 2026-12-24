#pragma once
#include <cmath>
#include <string>
#include <algorithm>
#include <cassert>
#include <functional>
#include <limits>
#include <numeric>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {

struct SuffixArray {
  int n;
  std::vector<int> sa, rank, height;
  mutable std::vector<std::vector<int>> st;
  static SuffixArray with_rmq(std::string_view s) { return SuffixArray(s, true); }
  explicit SuffixArray(std::string_view s, bool rmq = false)
      : n(s.size()), sa(n), rank(n), height(n) {
    // 末尾追加唯一最小字符，将后缀排序转成循环移位排序
    int m = n + 1;
    std::vector<int> p(m), q(m), c(m), d(m), cnt(std::max(m, 257));
    for (int i = 0; i < n; ++i) c[i] = 1 + (unsigned char)s[i];
    std::ranges::iota(q, 0);
    auto sort_first = [&]() {
      std::ranges::fill(cnt, 0);
      for (int x : c) ++cnt[x];
      std::partial_sum(cnt.begin(), cnt.end(), cnt.begin());
      for (int i = m - 1; i >= 0; --i) p[--cnt[c[q[i]]]] = q[i];
    };
    sort_first();
    for (int k = 1; k < m; k *= 2) {
      for (int i = 0; i < m; ++i) q[i] = (p[i] + m - k) % m;
      sort_first();
      d[p[0]] = 0;
      for (int i = 1; i < m; ++i) {
        int a = p[i - 1], b = p[i];
        d[b] = d[a] + (c[a] != c[b] || c[(a + k) % m] != c[(b + k) % m]);
      }
      c.swap(d);
      if (c[p.back()] == n) break;
    }
    std::ranges::copy(p | std::views::drop(1), sa.begin());
    finish(s, rmq);
  }
  // 原构造函数继续用倍增。sais() 返回同一类型，两种方法共享 Kasai 与 RMQ。
  // string_view 按无符号字节排序，包含 '\0' 的串也无需手动添加哨兵。
  static SuffixArray sais(std::string_view s, bool rmq = false) {
    std::vector<int> a; a.reserve(s.size() + 1);
    for (unsigned char c : s) a.push_back(int(c) + 1);
    a.push_back(0);
    return SuffixArray(a, 256, rmq, WithSentinel{});
  }
  // 元素属于 [0,upper]，时间和空间 O(n+upper)，稀疏大值域请先离散化。
  static SuffixArray sais(const std::vector<int> &s, int upper, bool rmq = false) {
    assert(upper >= 0 && upper <= std::numeric_limits<int>::max() - 2);
    std::vector<int> a; a.reserve(s.size() + 1);
    for (int c : s) {
      assert(0 <= c && c <= upper);
      a.push_back(c + 1);
    }
    a.push_back(0);
    return SuffixArray(a, upper + 1, rmq, WithSentinel{});
  }

  // 任意可排序序列，先离散化，整体 O(n log n)。
  template <class T> static SuffixArray compressed(const std::vector<T> &s, bool rmq = false) {
    auto a = s;
    std::ranges::sort(a, std::less<>{});
    std::vector<int> b; b.reserve(s.size());
    for (const auto &x : s) b.push_back(std::ranges::lower_bound(a, x, std::less<>{}) - a.begin());
    return sais(b, int(s.size()), rmq);
  }
  int size() const { return n; }
  bool has_rmq() const { return !st.empty(); }
  // 比较两个半开子串，允许空串。
  int compare(int l, int r, int a, int b) const {
    assert(0 <= l && l <= r && r <= n && 0 <= a && a <= b && b <= n);
    int x = r - l, y = b - a;
    if (lcp(l, a) >= std::min(x, y)) return (x > y) - (x < y);
    return rank[l] < rank[a] ? -1 : 1;
  }

private:
  struct WithSentinel {};
  SuffixArray(const std::vector<int> &a, int upper, bool rmq, WithSentinel)
      : n(int(a.size()) - 1), sa(induce_sa(a, upper)), rank(n), height(n) {
    sa.erase(sa.begin()); // 唯一最小的哨兵后缀
    finish(a, rmq);
  }

  // 每轮输入 a 都以唯一的 0 结尾，返回的排列保留哨兵。
  static std::vector<int> induce_sa(const std::vector<int> &a, int upper) {
    int m = a.size();
    if (m == 1) return {0};
    std::vector<unsigned char> is_s(m); is_s[m - 1] = 1;
    for (int i = m - 2; i >= 0; --i) is_s[i] = a[i] == a[i + 1] ? is_s[i + 1] : a[i] < a[i + 1];
    auto lms = [&](int i) { return i > 0 && is_s[i] && !is_s[i - 1]; };
    std::vector<int> pos;
    for (int i = 1; i < m; ++i) if (lms(i)) pos.push_back(i);

    // 字符 c 的桶是 [bound[c],bound[c+1])。同一桶内 L 在 S 之前。
    std::vector<int> bound(std::size_t(upper) + 2), out(m);
    for (int c : a) ++bound[c + 1];
    std::partial_sum(bound.begin(), bound.end(), bound.begin());
    auto induce = [&](const std::vector<int> &seeds) {
      std::ranges::fill(out, -1);
      auto ptr = bound;
      for (int i : seeds | std::views::reverse) out[--ptr[a[i] + 1]] = i;
      ptr = bound;
      for (int i = 0; i < m; ++i) {
        int j = out[i] - 1;
        if (j >= 0 && !is_s[j]) out[ptr[a[j]]++] = j;
      }
      ptr = bound;
      for (int i = m - 1; i >= 0; --i) {
        int j = out[i] - 1;
        if (j >= 0 && is_s[j]) out[--ptr[a[j] + 1]] = j;
      }
    };
    induce(pos);
    // 比较到下一个 LMS（含端点）。各块仅与相邻排名比较，合计 O(m)。
    auto equal_block = [&](int x, int y) {
      for (int d = 0;; ++d) {
        if (a[x + d] != a[y + d] || is_s[x + d] != is_s[y + d]) return false;
        if (d > 0 && (lms(x + d) || lms(y + d))) return lms(x + d) && lms(y + d);
      }
    };
    int k = pos.size(), classes = 0;
    std::vector<int> sorted; sorted.reserve(k);
    // LMS 不相邻，位置整除 2 后仍互不相同。
    std::vector<int> name((m + 1) / 2);
    for (int i : out) if (lms(i)) {
      if (sorted.empty() || !equal_block(sorted.back(), i)) ++classes;
      name[i / 2] = classes - 1;
      sorted.push_back(i);
    }
    assert(int(sorted.size()) == k);
    if (classes < k) {
      std::vector<int> reduced(k);
      for (int i = 0; i < k; ++i) reduced[i] = name[pos[i] / 2];
      auto order = induce_sa(reduced, classes - 1);
      for (int i = 0; i < k; ++i) sorted[i] = pos[order[i]];
    }
    induce(sorted);
    return out;
  }

  template <class S> void finish(const S &s, bool rmq) {
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    for (int i = 0, k = 0; i < n; ++i) {
      if (!rank[i]) {
        k = 0;
        continue;
      }
      int j = sa[rank[i] - 1];
      while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
      height[rank[i]] = k;
      if (k) --k;
    }
    if (rmq) build_rmq();
  }

  mutable int width = 0;
  mutable std::vector<unsigned> masks;
  void table(std::vector<int> a) const {
    int m = a.size();
    st.clear();
    st.push_back(std::move(a));
    for (int k = 1; k <= m / 2; k *= 2) {
      std::vector<int> v(m - 2 * k + 1);
      for (int i = 0; i < (int)v.size(); ++i) v[i] = std::min(st.back()[i], st.back()[i + k]);
      st.push_back(std::move(v));
    }
  }
  int minimum(int from, int to) const { // 闭区间
    auto lookup = [&](int a, int b) {
      int k = 31 - __builtin_clz(b - a + 1);
      return std::min(st[k][a], st[k][b + 1 - (1 << k)]);
    };
    if (!width) return lookup(from, to);
    int a = from / width, b = to / width;
    auto local = [&](int base, int left, int right) {
      return height[base + __builtin_ctz(masks[right] & (~0u << (left - base)))];
    };
    if (a == b) return local(a * width, from, to);
    int v = std::min(local(a * width, from, (a + 1) * width - 1), local(b * width, b * width, to));
    return a + 1 == b ? v : std::min(v, lookup(a + 1, b - 1));
  }

public:
  void build_rmq() const {
    if (has_rmq() && !width) return;
    width = 0;
    std::vector<unsigned>().swap(masks);
    table(height);
  }
  // 块内掩码记录到当前位置的递增栈，块间仅对各块最小值建 ST。
  void build_linear_rmq() const {
    if (has_rmq() && width) return;
    width = 32 - __builtin_clz(n | 1);
    masks.resize(n);
    std::vector<int> mins;
    for (int i = 0; i < n; ) {
      int base = i, end = i + std::min(width, n - i);
      unsigned mask = 0;
      for (; i < end; ++i) {
        while (mask) {
          int top = 31 - __builtin_clz(mask);
          if (height[base + top] < height[i]) break;
          mask ^= 1u << top;
        }
        masks[i] = mask |= 1u << (i - base);
      }
      mins.push_back(height[base + __builtin_ctz(mask)]);
    }
    table(std::move(mins));
  }
  // 允许空后缀 n。首次需要 RMQ 时自动建立线性空间索引。
  struct LcpChange { int l, r, value; };
  // 第 k 行是后缀 sa[k] 与各排名后缀的 LCP。初始行与逐行覆盖事件合计 O(n)。
  // 行列均为 0 基。由 k 到 k+1 时按 events[k] 覆盖列区间 [l,r)。
  auto lcp_changes() const {
    std::vector<int> first(n);
    std::vector<std::vector<LcpChange>> events(n ? n - 1 : 0);
    if (n) first[0] = n - sa[0];
    for (int i = 1; i < n; ++i) first[i] = std::min(first[i-1], height[i]);
    // 左侧取旧值与新相邻高度的较小值。右侧反向模拟，记录覆盖前的各段。
    for (int step : {1, -1}) {
      std::vector<LcpChange> stack;
      for (int i = step == 1 ? 0 : n-1; 0 <= i && i < n; i += step) {
        stack.push_back({i, i+1, n-sa[i]});
        int j = i + step;
        if (j < 0 || j >= n) break;
        int h = height[std::max(i,j)], l = i, r = i+1;
        while (!stack.empty() && stack.back().value > h) {
          auto x = stack.back();
          stack.pop_back();
          if (step < 0) events[j].push_back(x);
          l = std::min(l,x.l);
          r = std::max(r,x.r);
        }
        if (n-sa[i] > h) {
          if (step > 0) events[i].push_back({l,r,h});
          stack.push_back({l,r,h});
        }
      }
    }
    return std::pair{std::move(first),std::move(events)};
  }

  int lcp(int i, int j) const {
    assert(0 <= i && i <= n && 0 <= j && j <= n);
    if (i == j) return n - i;
    if (i == n || j == n) return 0;
    if (!has_rmq()) build_linear_rmq();
    int l = rank[i], r = rank[j];
    if (l > r) std::swap(l, r);
    return minimum(l + 1, r);
  }
  // [l,r) 的最短非空相同前后缀长度。无真边界返回整段长，空串返回 0。
  // 首次准备 RMQ 后每次 O(√n)。参考并致谢 maspypy/library/string/substring_shortest_border.hpp。
  int shortest_border(int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    int best = r - l, k = int(std::sqrt(n));
    for (int d = 1; d <= k && d < best; ++d)
      if (lcp(l, r - d) >= d)
        return d;
    if (best <= k + 1)
      return best;
    // 最短边界本身没有真边界，因此其出现位置不重叠，排名连续且至多 n/(k+1) 个。
    int i = rank[l], radius = n / (k + 1);
    for (int j = std::max(0, i - radius); j <= std::min(n - 1, i + radius); ++j) {
      int d = r - sa[j];
      if (0 < d && d < best && lcp(l, sa[j]) >= d)
        best = d;
    }
    return best;
  }
  // rank[i][d] 为 s[i,i+d) 在所有长度 1..limit 的非空子串中的 0 基去重排名。
  // 无效项为 −1，默认不限长度。时间与空间 O(n(limit+1))，不同子串数须能用 int 表示。
  std::vector<std::vector<int>> substring_ranks(int limit = -1) const {
    if (limit < 0 || limit > n)
      limit = n;
    std::vector out(n, std::vector<int>(limit + 1, -1));
    int next = 0;
    for (int i = 0; i < n; ++i) {
      int l = sa[i];
      for (int d = 1; d <= std::min(n - l, limit); ++d)
        out[l][d] = d <= height[i] ? out[sa[i - 1]][d] : next++;
    }
    return out;
  }
  long long distinct() const {
    return 1LL * n * (n + 1) / 2 - std::accumulate(height.begin(), height.end(), 0LL);
  }

  // 返回所有以 s[l,r) 为前缀的后缀排名区间。
  std::pair<int, int> interval(int l, int r) const {
    assert(0 <= l && l < r && r <= n);
    int lo = -1, hi = rank[l];
    while (hi - lo > 1) {
      int x = (lo + hi) / 2;
      if (lcp(sa[x], l) >= r - l) hi = x;
      else lo = x;
    }
    int first = hi;
    lo = rank[l];
    hi = n;
    while (hi - lo > 1) {
      int x = (lo + hi) / 2;
      if (lcp(sa[x], l) >= r - l) lo = x;
      else hi = x;
    }
    return {first, hi};
  }
};

using SA = SuffixArray;

// 0 基后缀两两最长公共前缀，表项 [i][j] 对应 a[i:] 与 b[j:]。O(nm)。
template <class A, class B> auto all_pairs_lcp(const A &a, const B &b) {
  int n = a.size(), m = b.size();
  std::vector out(n, std::vector<int>(m));
  for (int i = n - 1; i >= 0; --i)
    for (int j = m - 1; j >= 0; --j)
      if (a[i] == b[j])
        out[i][j] = 1 + (i + 1 < n && j + 1 < m ? out[i + 1][j + 1] : 0);
  return out;
}

// 多串共享后缀数组。按片段长度截断 LCP，无需预留分隔符。编号和区间 0 基。
class StringCompare {
  std::vector<int> start{0};
  static std::string pack(const std::vector<std::string> &words, std::vector<int> &pos) {
    std::string data;
    for (const auto &s : words) {
      data += s;
      pos.push_back(data.size());
    }
    return data;
  }
  SuffixArray index;

public:
  struct Slice {
    int id, l, r;
  };
  explicit StringCompare(const std::vector<std::string> &words) : index(pack(words, start)) {}
  int length(int i) const { return start[i + 1] - start[i]; }
  Slice whole(int i) const { return {i, 0, length(i)}; }
  int lcp(Slice a, Slice b) const {
    assert(0 <= a.l && a.l <= a.r && a.r <= length(a.id));
    assert(0 <= b.l && b.l <= b.r && b.r <= length(b.id));
    return std::min({a.r - a.l, b.r - b.l, index.lcp(start[a.id] + a.l, start[b.id] + b.l)});
  }
  // 比较两个 [l,r) 片段，按字典序返回 −1、0、1。
  int compare(Slice a, Slice b) const {
    int i = start[a.id], j = start[b.id];
    return index.compare(i + a.l, i + a.r, j + b.l, j + b.r);
  }
  // 比较两组片段的拼接结果，跳过空片段，耗时与片段数成正比。
  int compare_concat(const std::vector<Slice> &a, const std::vector<Slice> &b) const {
    int i = 0, j = 0, x = 0, y = 0;
    for (;;) {
      while (i < int(a.size()) && a[i].r - a[i].l == x)
        ++i, x = 0;
      while (j < int(b.size()) && b[j].r - b[j].l == y)
        ++j, y = 0;
      if (i == int(a.size()) || j == int(b.size()))
        return (i < int(a.size())) - (j < int(b.size()));
      auto u = a[i], v = b[j];
      u.l += x;
      v.l += y;
      int k = lcp(u, v);
      if (!k)
        return compare(u, v);
      x += k;
      y += k;
    }
  }
};
}
