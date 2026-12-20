#pragma once
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// 配套 AC 按需建表。两种方向各建一个实例，不共用同一份树状数组。
template <bool SubtreeUpdate, class T = long long> class FailIndex {
  std::vector<int> in, out;
  std::vector<T> bit;
  void add_at(int i, T x) {
    for (++i; i < (int)bit.size(); i += i & -i) bit[i] += x;
  }
  T prefix(int r) const {
    T x{};
    for (; r; r -= r & -r) x += bit[r];
    return x;
  }

public:
  template <class AC> explicit FailIndex(const AC &ac)
      : in(ac.size()), out(ac.size(), 1), bit(ac.size() + 1) {
    int n = ac.size();
    if constexpr (requires { ac.built(); ac.build(); }) ac.build();
    assert((int)ac.order.size() == n);
    // 逆 BFS 求子树大小。正序为每个孩子从父亲的剩余区间中切出一段。
    for (int i = n - 1; i; --i) {
      int v = ac.order[i];
      out[ac.t[v].fail] += out[v];
    }
    std::vector<int> cursor(n);
    for (int v : ac.order) {
      if (v) {
        int p = ac.t[v].fail;
        in[v] = cursor[p];
        cursor[p] += out[v];
      }
      out[v] += in[v];
      cursor[v] = in[v] + 1;
    }
  }
  std::pair<int, int> interval(int v) const {
    assert(0 <= v && v < (int)in.size());
    return {in[v], out[v]};
  }
  void add(int v, T delta) {
    auto [l, r] = interval(v);
    add_at(l, delta);
    if constexpr (SubtreeUpdate) add_at(r, -delta);
  }
  T query(int v) const {
    auto [l, r] = interval(v);
    if constexpr (SubtreeUpdate) return prefix(l + 1);
    else return prefix(r) - prefix(l);
  }
};
using ActivePatterns = FailIndex<true>;  // add(模式终点,权重增量)，query(扫描状态)
using PrefixVisits = FailIndex<false>;  // add(扫描状态,次数增量)，query(模式终点)

// 版本 0 为空串。版本 i 在 parent[i] 后追加 label[i]，要求 parent[i] < i。
// queries 中每项是 {版本, 模式终点}，返回对应出现次数，允许重叠和空模式。
template <class AC, class Labels>
std::vector<int> version_counts(const AC &ac, const std::vector<int> &parent, const Labels &label,
                                const std::vector<std::pair<int, int>> &queries) {
  int n = parent.size(), q = queries.size();
  assert(n > 0 && (int)label.size() == n);
  std::vector<int> first(n, -1), sibling(n), head(n, -1), next(q), ans(q), state(n);
  for (int i = 1; i < n; ++i) {
    int p = parent[i];
    assert(0 <= p && p < i);
    state[i] = ac.step(state[p], label[i]);
    sibling[i] = first[p]; first[p] = i;
  }
  for (int i = 0; i < q; ++i) {
    int v = queries[i].first;
    assert(0 <= v && v < n);
    next[i] = head[v]; head[v] = i;
  }
  PrefixVisits visits(ac);
  // 非递归 DFS，每次进点压入一个前缀，退回父亲前撤销。
  int v = 0;
  while (true) {
    visits.add(state[v], 1);
    for (int i = head[v]; i != -1; i = next[i]) ans[i] = visits.query(queries[i].second);
    if (first[v] != -1) {
      v = first[v];
      continue;
    }
    while (true) {
      visits.add(state[v], -1);
      if (!v) return ans;
      if (sibling[v] != -1) {
        v = sibling[v];
        break;
      }
      v = parent[v];
    }
  }
}
} // namespace cp
