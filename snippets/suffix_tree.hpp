#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

namespace cp {
// 从已排序的非空后缀和相邻 LCP 离线构造压缩后缀树。
// 若某后缀恰是另一后缀的前缀，允许长度为 0 的终止叶边。
// depth 不计终止符。order 是父在前的遍历序，逆序可做树 DP。
struct SuffixTree {
  int n;
  std::vector<int> parent, depth, start, order;
  std::vector<std::vector<int>> children;
  SuffixTree(const std::vector<int> &sa, const std::vector<int> &height) : n(sa.size()) {
    assert(height.size() == sa.size());
    auto node = [&](int p, int d, int pos) {
      int v = parent.size();
      parent.push_back(p);
      depth.push_back(d);
      start.push_back(pos);
      children.emplace_back();
      if (p >= 0) children[p].push_back(v);
      return v;
    };
    std::vector<int> path{node(-1, 0, -1)};
    for (int i = 0; i < n; ++i) {
      int h = height[i];
      assert(0 <= h && h <= n - sa[i] && (i || !h));
      while (depth[path.back()] > h) path.pop_back();
      int p = path.back();
      if (depth[p] < h) {
        int old = children[p].back();
        children[p].pop_back();
        int v = node(p, h, -1);
        parent[old] = v;
        children[v].push_back(old);
        path.push_back(v);
        p = v;
      }
      node(p, n - sa[i], sa[i]);
    }
    order.push_back(0);
    for (int i = 0; i < (int)order.size(); ++i)
      for (int u : children[order[i]]) order.push_back(u);
  }
  template <class T, class Merge> void fold_up(std::vector<T> &f, Merge merge) const {
    assert(f.size() == order.size());
    for (int i = (int)order.size() - 1; i; --i) {
      int v = order[i], p = parent[v];
      merge(p, v, f[p], f[v]);
    }
  }
  int size() const { return order.size(); }
  template <class T, class Inherit> void fold_down(std::vector<T> &f, Inherit inherit) const {
    assert(f.size() == order.size());
    for (int v : order) if (v) {
      int p = parent[v];
      inherit(p, v, f[p], f[v]);
    }
  }
  // 起点 i 的权为 weight[i]，最大化非空子串长度乘以其所有出现的权值和。
  long long max_weighted_product(const std::vector<int> &weight) const {
    assert((int)weight.size() == n);
    std::vector<long long> sum(size());
    for (int v : order) if (start[v] >= 0) {
      assert(weight[start[v]] >= 0);
      sum[v] = weight[start[v]];
    }
    fold_up(sum, [](int, int, long long &a, long long b) { a += b; });
    long long ans = 0;
    for (int v : order) ans = std::max(ans, sum[v] * depth[v]);
    return ans;
  }
  // 两次出现互不相交时的最大长度。答案可能在压缩边内部。
  int longest_disjoint() const {
    struct Span { int lo, hi; };
    std::vector<Span> span(size(), {n, -1});
    for (int v : order) if (start[v] >= 0) span[v] = {start[v], start[v]};
    fold_up(span, [](int, int, Span &x, Span y) {
      x.lo = std::min(x.lo, y.lo);
      x.hi = std::max(x.hi, y.hi);
    });
    int ans = 0;
    for (int v : order) ans = std::max(ans, std::min(depth[v], span[v].hi - span[v].lo));
    return ans;
  }
  int longest_repeated(int k) const {
    assert(k > 0);
    std::vector<int> cnt(order.size());
    for (int v : order) cnt[v] = (start[v] >= 0);
    fold_up(cnt, [](int, int, int &x, int y) { x += y; });
    int ans = 0;
    for (int v : order) if (cnt[v] >= k) ans = std::max(ans, depth[v]);
    return ans;
  }
};
} // namespace cp
