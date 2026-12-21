#pragma once
#include <cassert>
#include <vector>

namespace cp {
// Core 用 cp::SAM<> 或 cp::sparse_suffix_automaton。仅记录旧节点被覆盖的字段。
template <class Core> class RollbackSAM {
  static_assert(Core::plain, "external hooks cannot be rolled back");
  struct Change { int v, c, old; };
  struct Frame { int states, mark, last; };
  std::vector<Change> log;
  std::vector<Frame> path;
  Core a;
  int tail = 0;
  long long count = 0;

public:
  const Core &index() const { return a; }
  int last() const { return tail; }
  int size() const { return path.size(); }
  int checkpoint() const { return size(); }
  long long distinct() const { return count; }
  int push(char c) { return push_code(Core::code(c)); }
  int push_code(int c) {
    path.push_back({a.states(), int(log.size()), tail});
    tail = a.append_(tail, c, [&](int v, int x, int old) { log.push_back({v, x, old}); });
    count += a.len(tail) - a.len(a.link(tail));
    return tail;
  }
  void pop() {
    assert(size());
    auto [n, mark, prev] = path.back();
    path.pop_back();
    count -= a.len(tail) - a.len(a.link(tail));
    tail = prev;
    while ((int)log.size() > mark) {
      auto [v, c, old] = log.back();
      log.pop_back();
      if (c < 0) {
        a.link_[v] = old;
        continue;
      }
      if constexpr (!Core::sigma) {
        if (old < 0) {
          a.nxt_[v].erase(c);
          continue;
        }
      }
      a.nxt_[v][c] = old;
    }
    a.nxt_.resize(n);
    a.ord.clear();
    a.len_.resize(n);
    a.link_.resize(n);
  }
  void rollback(int k) {
    assert(0 <= k && k <= size());
    while (size() > k) pop();
  }
};
} // namespace cp
