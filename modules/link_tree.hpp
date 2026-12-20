#ifndef CP_STRING_LINK_TREE_HPP
#define CP_STRING_LINK_TREE_HPP
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace cp {

//  只依赖 (parent 数组, 父在前的拓扑序)，因此对 PAM / AC 自动机的 fail
//  树同样适用。 全程无递归 (链接树深度可达 n，递归 dfs 会爆栈)。
//
//  dfs 序按 "重儿子优先" 的先序给出，所以同时满足:
//    * 子树 v   = tin 区间 [tin[v], tin[v]+sz[v])
//    * 重链     = tin 上连续的一段，深度递增
//  顶点 v 在序列中的位置 tin[v]，位置 i 上的顶点 vtx[i]。
// ============================================================================
struct link_tree {
public:
  std::vector<int> par, topo; // 父亲（根为 -1）、拓扑序（父在前）
  std::vector<int> dep, sz, tin, vtx, heavy, top;

  link_tree() = default;
  template <class AC> static link_tree from_ac(const AC &a) {
    if constexpr (requires { a.built(); a.build(); }) a.build();
    assert((int)a.order.size() == a.size());
    std::vector<int> p(a.size(), -1);
    for (int v = 1; v < a.size(); ++v) p[v] = a.t[v].fail;
    return {std::move(p), a.order};
  }
  template <class PAM> static link_tree from_pam(const PAM &a) {
    std::vector<int> p(a.size(), -1);
    for (int v = 2; v < a.size(); ++v) p[v] = a.t[v].link;
    return from_parent(std::move(p));
  }
  template <class Border> static link_tree from_border(const Border &a) {
    auto p = a.parent; p[0] = -1;
    return from_parent(std::move(p));
  }
  // 仅当父编号先于子编号时使用。森林中所有根的父亲均为 -1。
  static link_tree from_parent(std::vector<int> p) {
    std::vector<int> ord(p.size());
    for (int v = 0; v < (int)p.size(); ++v) {
      assert(-1 <= p[v] && p[v] < v);
      ord[v] = v;
    }
    return {std::move(p), std::move(ord)};
  }
  template <class SAM> explicit link_tree(const SAM &sam) : link_tree(sam.links(), sam.order()) {}
  link_tree(std::vector<int> parent, std::vector<int> topological)
      : par(std::move(parent)), topo(std::move(topological)) {
    int n = (int)par.size();
    assert((int)topo.size() == n);
    sz.assign(n, 1); heavy.assign(n, -1); dep.assign(n, 0);
    tin.assign(n, 0); top.assign(n, 0); vtx.assign(n, 0);
    for (int i = n - 1; i >= 0; i--) { // 子在前: 求 sz、重儿子
      int v = topo[i], p = par[v];
      if (p < 0) continue;
      sz[p] += sz[v];
      if (heavy[p] < 0 || sz[v] > sz[heavy[p]]) heavy[p] = v;
    }
    std::vector<int> nx(n, 0); // nx[v] = 下一个轻儿子应分到的 tin
    int clk = 0;
    for (int v : topo) { // 父在前: 分配 dfs 序
      int p = par[v];
      if (p < 0) {
        tin[v] = clk;
        clk += sz[v];
        top[v] = v;
      } else {
        dep[v] = dep[p] + 1;
        if (heavy[p] == v) {
          tin[v] = tin[p] + 1;
          top[v] = top[p];
        } else {
          tin[v] = nx[p];
          nx[p] += sz[v];
          top[v] = v;
        }
      }
      nx[v] = tin[v] + 1 + (heavy[v] >= 0 ? sz[heavy[v]] : 0);
      vtx[tin[v]] = v;
    }
  }

  int size() const { return (int)par.size(); }
  int tout(int v) const { return tin[v] + sz[v]; } // 子树区间 [tin, tout)

  std::pair<int, int> subtree(int v) const { return {tin[v], tout(v)}; }
  int jump(int v, int k) const {
    assert(k >= 0);
    if (k > dep[v]) return -1;
    while (k > dep[v] - dep[top[v]]) {
      k -= dep[v] - dep[top[v]] + 1;
      v = par[top[v]];
    }
    return vtx[tin[v] - k];
  }
  bool is_ancestor(int u, int v) const { // u 是 v 的祖先 (含自身)
    return tin[u] <= tin[v] && tin[v] < tin[u] + sz[u];
  }
  int lca(int u, int v) const { // 不同树返回 -1
    while (top[u] != top[v]) {
      if (dep[top[u]] > dep[top[v]]) u = par[top[u]];
      else v = par[top[v]];
      if (u < 0 || v < 0) return -1;
    }
    return dep[u] < dep[v] ? u : v;
  }

  // 所有关键点须在 root 子树内。返回先序 (原编号, 虚父原编号)，根的虚父为 -1。
  std::vector<std::pair<int, int>> virtual_tree(std::vector<int> keys, int root = 0) const {
    keys.push_back(root);
    auto cmp = [&](int u, int v) { return tin[u] < tin[v]; };
    std::ranges::sort(keys, cmp);
    int k = keys.size();
    for (int i = 1; i < k; ++i) {
      assert(is_ancestor(root, keys[i - 1]) && is_ancestor(root, keys[i]));
      keys.push_back(lca(keys[i - 1], keys[i]));
    }
    std::ranges::sort(keys, cmp);
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    std::vector<int> stack;
    std::vector<std::pair<int, int>> ans;
    for (int v : keys) {
      while (!stack.empty() && !is_ancestor(stack.back(), v)) stack.pop_back();
      ans.emplace_back(v, stack.empty() ? -1 : stack.back());
      stack.push_back(v);
    }
    return ans;
  }

  // 每组覆盖 root 到所有关键点的路径并（含 root，即便该组为空）。
  std::vector<int> path_union_counts(const std::vector<std::vector<int>> &groups,
                                     int root = 0) const {
    std::vector<int> diff(par.size());
    for (const auto &keys : groups) {
      for (auto [v, p] : virtual_tree(keys, root)) {
        ++diff[v];
        if (p >= 0) --diff[p];
      }
      if (par[root] >= 0) --diff[par[root]];
    }
    for (int i = (int)topo.size() - 1; i >= 0; --i) {
      int v = topo[i];
      if (par[v] >= 0) diff[par[v]] += diff[v];
    }
    return diff;
  }

  // 同一棵树内的顶点路径 u..v 分解成若干 tin 半开区间 f(l, r)。区间顺序不保证
  // (适用于可交换运算)。
  template <class F> void for_each_path(int u, int v, F f) const {
    while (top[u] != top[v]) {
      if (dep[top[u]] < dep[top[v]]) std::swap(u, v);
      f(tin[top[u]], tin[u] + 1);
      u = par[top[u]];
    }
    if (dep[u] > dep[v]) std::swap(u, v);
    f(tin[u], tin[v] + 1);
  }
  // v 到根的路径，f(l, r) 从 v 往根方向依次给出 (自底向上)
  template <class F> void for_each_to_root(int v, F f) const {
    for (; v != -1; v = par[top[v]]) f(tin[top[v]], tin[v] + 1);
  }

  // 从 v 往根走，返回【最浅】的满足 pred 的祖先。
  // 前提: pred(v) 为真，且沿根方向单调 (真...真 假...假)。  O(log n)
  template <class Pred> int top_most(int v, Pred pred) const {
    assert(pred(v));
    while (true) {
      int t = top[v];
      if (!pred(t)) {                 // 答案在当前重链内部: tin 上二分
        int lo = tin[t], hi = tin[v]; // pred(vtx[lo]) = 假, pred(vtx[hi]) = 真
        while (hi - lo > 1) {
          int mid = (lo + hi) >> 1;
          if (pred(vtx[mid])) hi = mid;
          else lo = mid;
        }
        return vtx[hi];
      }
      int p = par[t];
      if (p < 0 || !pred(p)) return t;
      v = p;
    }
  }
  // SAM 专用: v 的最长串的长为 k 的后缀所在的节点 (要求 1 <= k <= len(v))。
  // 即 "子串 s[l,r) 所在节点" = locate(sam, ids[r-1], r-l)。
  template <class SAM> int locate(const SAM &sam, int v, int k) const {
    return top_most(v, [&](int u) { return sam.len(u) >= k; });
  }

  // ---- 树上 dp 通用骨架 ---------------------------------------------------
  // 自底向上: 按 "子在前" 依次执行  a[par] = op(a[par], a[v])
  //   出现次数:  fold_up(cnt, plus);     endpos 合并: fold_up(rt, [&](int x,int
  //   y){return seg.merge(x,y);})
  template <class T, class F> void fold_up(std::vector<T> &a, F op) const {
    assert((int)a.size() == size());
    for (int i = size() - 1; i >= 0; i--) {
      int v = topo[i], p = par[v];
      if (p >= 0) a[p] = op(a[p], a[v]);
    }
  }
  // 自顶向下: 按 "父在前" 依次执行  a[v] = op(a[par], a[v])   (根到 v
  // 路径上的前缀累积)
  template <class T, class F> void fold_down(std::vector<T> &a, F op) const {
    assert((int)a.size() == size());
    for (int v : topo) {
      int p = par[v];
      if (p >= 0) a[v] = op(a[p], a[v]);
    }
  }
};
using LinkTree = link_tree;

} // namespace cp
#endif // CP_STRING_LINK_TREE_HPP
