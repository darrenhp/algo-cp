#pragma once
#include <array>
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// 支持 BorderTree 或 AC，配套 AC 按需建表。两种方向各建一个实例，不共用同一份树状数组。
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

  // 根为 0，order(i) 按父在前的顺序枚举节点。
  template <class Order, class Parent> void init(Order order, Parent parent) {
    int n = in.size();
    for (int i = n - 1; i; --i) {
      int v = order(i);
      out[parent(v)] += out[v];
    }
    std::vector<int> cursor(n);
    for (int i = 0; i < n; ++i) {
      int v = order(i);
      if (v) {
        int p = parent(v);
        in[v] = cursor[p];
        cursor[p] += out[v];
      }
      out[v] += in[v];
      cursor[v] = in[v] + 1;
    }
  }

public:
  template <class Tree> explicit FailIndex(const Tree &a)
      : in(a.size()), out(a.size(), 1), bit(a.size() + 1) {
    if constexpr (requires { a.parent[0]; a.depth[0]; }) {
      init([](int i) { return i; }, [&](int v) { return a.parent[v]; });
    } else {
      if constexpr (requires { a.built(); a.build(); }) a.build();
      assert((int)a.order.size() == a.size());
      init([&](int i) { return a.order[i]; }, [&](int v) { return a.t[v].fail; });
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

// 每项 {d,l,r} 统计前缀 [0,d) 在 [l,r) 内的完整出现，允许重叠。
// 空前缀匹配 r-l+1 个边界。O((n+q) log(n+2)) 时间，O(n+q) 空间。
template <class Border>
std::vector<int> prefix_occurrences(const Border &tree, const std::vector<std::array<int, 3>> &queries) {
  int n = tree.size() - 1, q = queries.size();
  std::vector<int> head(n + 1, -1), next(2 * q), ans(q);
  auto schedule = [&](int t, int e) {
    next[e] = head[t];
    head[t] = e;
  };
  for (int i = 0; i < q; ++i) {
    auto [d, l, r] = queries[i];
    assert(0 <= d && d <= n && 0 <= l && l <= r && r <= n);
    if (!d) ans[i] = r - l + 1;
    else if (d <= r - l) {
      schedule(r, 2 * i);
      schedule(l + d - 1, 2 * i + 1);
    }
  }
  FailIndex<false, int> visits(tree);
  for (int t = 0; t <= n; ++t) {
    if (t) visits.add(t, 1);
    for (int e = head[t]; e >= 0; e = next[e]) {
      int i = e / 2, cnt = visits.query(queries[i][0]);
      ans[i] += (e & 1) ? -cnt : cnt;
    }
  }
  return ans;
}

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
