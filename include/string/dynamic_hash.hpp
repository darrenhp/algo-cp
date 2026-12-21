#pragma once
#include "../ds/string_hash_monoid.hpp"
#include "../ds/segtree.hpp"
#include <algorithm>
#include <cassert>
#include <string_view>

namespace cp {
// 下标从 0 开始，get(l,r) 同时返回 [l,r) 的正反指纹。
struct DynamicHash {
  using M = StringHashMonoid;
  using Node = M::S;
  int n;
  SegTree<M> tree;
  explicit DynamicHash(std::string_view s) : n(s.size()), tree(make_segtree<M>(s)) {}
  void set(int i, char c) { tree.set(i, M::leaf(c)); }
  Node get(int l, int r) const { return tree.prod(l, r); }
  // 同一串的两后缀 LCP，可选长度上限。O(log² n)，哈希判等有碰撞概率。
  int lcp(int i, int j, int limit) const {
    assert(0 <= i && i <= n && 0 <= j && j <= n && limit >= 0);
    int l = 0, r = std::min({n - i, n - j, limit});
    if (i == j) return r;
    while (l < r) {
      int m = l + (r - l + 1) / 2;
      if (get(i, i + m).forward == get(j, j + m).forward) l = m;
      else r = m - 1;
    }
    return l;
  }
  int lcp(int i, int j) const { return lcp(i, j, n); }
  bool is_pal(int l, int r) const {
    return get(l, r).is_pal();
  }
};

using DRH = DynamicHash;
}
