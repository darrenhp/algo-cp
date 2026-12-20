#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <string_view>
#include <vector>

namespace cp {
// 顶点 i 表示前缀 [0,i)，空前缀为根。静态树，首次祖先查询按需建倍增表。
struct BorderTree {
  int n;
  std::vector<int> parent, depth;
  std::vector<int> series;
  struct Group {
    int first, step, count;
    int last() const { return first - (count - 1) * step; }
  };
  // 每组 first, first-step, ..., last()。排除空串，默认排除自身。
  std::vector<Group> groups(int v, bool include_self = false) const {
    check(v);
    std::vector<Group> ans;
    if (!include_self) v = parent[v];
    for (; v; v = series[v]) {
      int d = v - parent[v];
      ans.push_back({v, d, (v - series[v]) / d});
    }
    return ans;
  }
  mutable std::vector<std::vector<int>> up;
  bool has_lifting() const { return !up.empty(); }
  static BorderTree with_lifting(std::string_view s) { return BorderTree(s, true); }

  // 非空真 border，按长度从大到小编号，k 从 1 开始，无解返回 0。
  int kth_border(int v, int k) const {
    assert(k > 0);
    return jump(v, k);
  }
  int border_count(int v) const { check(v); return v ? depth[v] - 1 : 0; }
  bool is_border(int u, int v) const {
    check(u); check(v);
    return 0 < u && u < v && depth[u] < depth[v] && jump(v, depth[v] - depth[u]) == u;
  }
  int period(int v) const { check(v); return v - parent[v]; }
  // 最大整次重复数；不完整重复记为 1，空串记为 0。
  int exponent(int v) const {
    int d = period(v);
    if (!v) return 0;
    return v % d ? 1 : v / d;
  }

  explicit BorderTree(std::string_view s, bool lifting = false)
      : BorderTree(s, lifting, Raw{}) {}
  template <class T> static BorderTree from_sequence(const std::vector<T> &s, bool lifting = false) {
    return BorderTree(s, lifting, Raw{});
  }
  int size() const { return n + 1; }
  // 在含 v 自身的祖先链上找不超过 limit 的最大长度。
  int longest_at_most(int v, int limit) const {
    check(v);
    assert(limit >= 0);
    if (v <= limit) return v;
    build_lifting();
    for (int j = (int)up.size() - 1; j >= 0; --j)
      if (up[j][v] > limit) v = up[j][v];
    return parent[v];
  }
  // 复用已经算出的零下标 pi，适用于任意字符类型。
  explicit BorderTree(const std::vector<int> &pi, bool lifting = false)
      : n(pi.size()), parent(n + 1), depth(n + 1) {
    std::ranges::copy(pi, parent.begin() + 1);
    finish(lifting);
  }
  std::vector<std::vector<int>> children() const {
    std::vector<std::vector<int>> g(n + 1);
    for (int i = 1; i <= n; ++i) g[parent[i]].push_back(i);
    return g;
  }
  // 默认枚举所有非空真 border，从长到短。
  std::vector<int> borders(int v, bool include_self = false) const {
    check(v);
    std::vector<int> ans;
    for (int i = include_self ? v : parent[v]; i; i = parent[i]) ans.push_back(i);
    return ans;
  }
  template <class T, class Op> void fold_up(std::vector<T> &f, Op op) const {
    assert((int)f.size() == n + 1);
    for (int i = n; i > 0; --i) f[parent[i]] = op(f[parent[i]], f[i]);
  }
  template <class T, class Op> void fold_down(std::vector<T> &f, Op op) const {
    assert((int)f.size() == n + 1);
    for (int i = 1; i <= n; ++i) f[i] = op(f[parent[i]], f[i]);
  }
  std::vector<int> counts() const {
    std::vector<int> f(n + 1, 1);
    fold_up(f, std::plus<int>());
    return f;
  }
  // 整串出现至少 k 次的最长非空真 Border，允许相交，无解返回 0。
  int frequent_border(int k) const {
    assert(k > 0);
    if (k > n) return 0;
    if (frequent.empty()) {
      auto occ = counts();
      frequent.resize(n + 1);
      for (int b = parent[n]; b; b = parent[b])
        frequent[occ[b]] = std::max(frequent[occ[b]], b);
      for (int i = n; i > 1; --i)
        frequent[i - 1] = std::max(frequent[i - 1], frequent[i]);
    }
    return frequent[k];
  }
  // 每个前缀的最短覆盖长度。允许重叠，覆盖不能越界。无需倍增。
  std::vector<int> shortest_covers() const {
    std::vector<int> cover(n + 1), last(n + 1);
    for (int i = 1; i <= n; ++i) {
      int k = cover[parent[i]];
      // 末次覆盖从 i-k 开始，之前必须至少连续覆盖到这个切点。
      cover[i] = k && last[k] >= i-k ? k : i;
      last[cover[i]] = i;
    }
    return cover;
  }
  void build_lifting() const {
    if (has_lifting()) return;
    up.push_back(parent);
    for (long long d = 2; d <= n; d *= 2) {
      std::vector<int> row(n + 1);
      for (int i = 1; i <= n; ++i) row[i] = up.back()[up.back()[i]];
      up.push_back(std::move(row));
    }
  }
  // 首次非平凡祖先查询 O(n log n)，后续 O(log n)。越过根时停在 0。
  int jump(int v, int k) const {
    check(v);
    assert(k >= 0);
    if (k >= depth[v]) return 0;
    if (!k) return v;
    build_lifting();
    for (int j = 0; k; k >>= 1, ++j) if (k & 1) v = up[j][v];
    return v;
  }
  int lca(int a, int b) const {
    check(a);
    check(b);
    if (depth[a] < depth[b]) std::swap(a, b);
    a = jump(a, depth[a] - depth[b]);
    if (a == b) return a;
    build_lifting();
    for (int j = (int)up.size() - 1; j >= 0; --j) if (up[j][a] != up[j][b]) {
      a = up[j][a];
      b = up[j][b];
    }
    return parent[a];
  }
  // 默认要求对两个前缀都是真 border。不存在时返回 0。
  int common_border(int a, int b, bool proper = true) const {
    int u = lca(a, b);
    return proper && (u == a || u == b) ? parent[u] : u;
  }

private:
  mutable std::vector<int> frequent;
  struct Raw {};
  template <class S> BorderTree(const S &s, bool lifting, Raw)
      : n(s.size()), parent(n + 1), depth(n + 1) {
    for (int i = 1; i < n; ++i) {
      int j = parent[i];
      while (j && s[i] != s[j]) j = parent[j];
      parent[i + 1] = j + (s[i] == s[j]);
    }
    finish(lifting);
  }
  void check(int i) const { assert(0 <= i && i <= n); }
  void finish(bool lifting) {
    series.resize(n + 1);
    for (int i = 1; i <= n; ++i) {
      assert(0 <= parent[i] && parent[i] < i);
      depth[i] = depth[parent[i]] + 1;
      int p = parent[i];
      series[i] = i - p == p - parent[p] ? series[p] : p;
    }
    if (lifting) build_lifting();
  }
};
} // namespace cp
