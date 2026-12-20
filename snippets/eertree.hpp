#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace cp {

template <int Sigma = 26, int Base = 'a', class Symbol = char> struct Eertree {
  using Sequence = std::conditional_t<std::is_same_v<Symbol, char>, std::string, std::vector<Symbol>>;
  using View = std::conditional_t<std::is_same_v<Symbol, char>, std::string_view, const Sequence &>;
  static constexpr int sigma = Sigma, offset = Base;
  int size() const { return t.size(); }
  void reserve(int n) { assert(n >= 0); t.reserve(n + 2); s.reserve(n); }
  void clear() { occ.clear(); t.clear(); t.resize(2); t[0].len = -1; s.clear(); last = 1; }

  struct Node {
    std::array<int, Sigma> next{};
    int len = 0, link = 0, diff = 0, series = 0, hits = 0;
  };
  std::vector<Node> t;
  Sequence s;
  int last = 1;
  explicit Eertree(View str = {}) : t(2) {
    t[0].len = -1;
    for (Symbol c : str) push(c);
  }
  int push(Symbol ch) {
    occ.clear();
    int i = s.size(), c;
    if constexpr (std::is_same_v<Symbol, char>) c = static_cast<unsigned char>(ch) - Base;
    else c = int(ch) - Base;
    assert(0 <= c && c < Sigma);
    s.push_back(ch);
    auto fit = [&](int v) {
      while (i <= t[v].len || s[i - 1 - t[v].len] != ch) v = t[v].link;
      return v;
    };
    int p = fit(last);
    if (!t[p].next[c]) {
      Node a;
      a.len = t[p].len + 2;
      a.link = a.len == 1 ? 1 : t[fit(t[p].link)].next[c];
      a.diff = a.len - t[a.link].len;
      a.series = a.diff == t[a.link].diff ? t[a.link].series : a.link;
      t[p].next[c] = t.size();
      t.push_back(a);
    }
    last = t[p].next[c];
    ++t[last].hits;
    return last;
  }
  // 每个等差组访问最长回文的节点，沿 series 链从长到短。
  template <class Visit> void for_each_series(int v, Visit visit) const {
    for (; v > 1; v = t[v].series) visit(v);
  }
  // 按创建顺序沿后缀链接传播。空串根 1 接收汇总，虚根 0 不参与。
  template <class T, class Op> void fold_up(std::vector<T> &f, Op op) const {
    assert(f.size() == t.size());
    for (int v = size() - 1; v >= 2; --v) {
      int p = t[v].link;
      f[p] = op(f[p], f[v]);
    }
  }
  template <class T, class Op> void fold_down(std::vector<T> &f, Op op) const {
    assert(f.size() == t.size());
    for (int v = 2; v < size(); ++v) f[v] = op(f[t[v].link], f[v]);
  }
private:
  mutable std::vector<int> occ;

public:
  // push / clear 后旧视图失效，包括没有新增节点的追加。
  const std::vector<int> &counts_view() const {
    if (occ.empty()) {
      occ.assign(size(), 0);
      for (int v = 2; v < size(); ++v) occ[v] = t[v].hits;
      fold_up(occ, [](int a, int b) { return a + b; });
    }
    return occ;
  }
  std::vector<int> counts() const { return counts_view(); }
  int count(int v) const {
    assert(2 <= v && v < size());
    return counts_view()[v];
  }

  // ans[k] 为回文特征至少 k 的出现数，k=1..n。奇数长度忽略中心。
  std::vector<long long> characteristics() const {
    int n = s.size();
    const auto &occ = counts_view();
    std::vector<long long> ans(n + 1);
    std::vector<int> head(size()), next(size()), path(n + 1), level(size());
    for (int v = 2; v < size(); ++v) {
      int p = t[v].link;
      next[v] = head[p];
      head[p] = v;
    }
    // 正编号入栈，负编号退出。path 只保留当前失配链上的节点。
    std::vector<int> stack{1};
    while (!stack.empty()) {
      int v = stack.back();
      stack.pop_back();
      if (v < 0) {
        path[t[-v].len] = 0;
        continue;
      }
      if (v > 1) {
        level[v] = 1 + level[path[t[v].len / 2]];
        ans[level[v]] += occ[v];
        path[t[v].len] = v;
      }
      stack.push_back(-v);
      for (int u = head[v]; u; u = next[u]) stack.push_back(u);
    }
    for (int k = n; k > 1; --k) ans[k-1] += ans[k];
    return ans;
  }

  // 半群合并每个等差组的前驱值。lift(x,i) 为所有合法末段统一追加一段。
  // 要求 merge 结合且可交换，zero 为单位元，不能在组内按段长区别计费。
  // lift 可额外接收只读 dp 表，用于合并回文段以外的转移，只能读下标 < i 的项。
  template <class T, class Merge, class Lift>
  static std::vector<T> partition_dp(View str, T empty, T zero, Merge merge,
                                     Lift lift) {
    Eertree a;
    int n = str.size(); a.reserve(n);
    std::vector<T> dp(n + 1, zero), best(n + 2, zero); dp[0] = empty;
    for (int i = 1; i <= n; ++i) {
      T acc = zero;
      for (int v = a.push(str[i - 1]); v > 1; v = a.t[v].series) {
        const auto &x = a.t[v];
        best[v] = dp[i - a.t[x.series].len - x.diff];
        if (x.diff == a.t[x.link].diff) best[v] = merge(best[v], best[x.link]);
        acc = merge(acc, best[v]);
      }
      if constexpr (std::is_invocable_v<Lift &, T &, int>) dp[i] = lift(acc, i);
      else dp[i] = lift(acc, i, static_cast<const std::vector<T> &>(dp));
    }
    return dp;
  }
  static int count_parts(View s, int mod = 1000000007) {
    assert(mod > 0);
    return partition_dp(
               s, 1 % mod, 0, [mod](int a, int b) { return int((a + 0LL + b) % mod); },
               [](int x, int) { return x; })
        .back();
  }

  static int min_parts(View str) {
    return partition_dp(
               str, 0, int(str.size() + 1), [](int x, int y) { return std::min(x, y); },
               [](int x, int) { return x + 1; })
        .back();
  }
};

template <int Sigma = 26, int Base = 'a', class Symbol = char> using PAM = Eertree<Sigma, Base, Symbol>;
} // namespace cp
