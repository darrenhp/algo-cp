#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <string>
#include <string_view>
#include <vector>

namespace cp {

template <int Sigma = 26, int Base = 'a'> struct Eertree {
  struct Node {
    std::array<int, Sigma> next{};
    int len = 0, link = 0, diff = 0, series = 0, hits = 0;
  };
  std::vector<Node> t;
  std::string s;
  int last = 1;
  explicit Eertree(const std::string &str = {}) : t(2) {
    t[0].len = -1;
    for (char c : str)
      push(c);
  }
  int push(char ch) {
    int i = s.size(), c = ch - Base;
    assert(0 <= c && c < Sigma);
    s += ch;
    auto fit = [&](int v) {
      while (i <= t[v].len || s[i - 1 - t[v].len] != ch)
        v = t[v].link;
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
  std::vector<int> counts() const {
    std::vector<int> f(t.size());
    for (int v = (int)t.size() - 1; v >= 2; --v) {
      f[v] += t[v].hits;
      f[t[v].link] += f[v];
    }
    return f;
  }

  // 半群合并每个等差组的前驱值。lift(x,i) 为所有合法末段统一追加一段。
  // 要求 merge 结合且可交换，zero 为单位元，不能在组内按段长区别计费。
  template <class T, class Merge, class Lift>
  static std::vector<T> partition_dp(std::string_view str, T empty, T zero,
                                     Merge merge, Lift lift) {
    Eertree a;
    int n = str.size();
    std::vector<T> dp(n + 1, zero), best(n + 2, zero);
    dp[0] = empty;
    for (int i = 1; i <= n; ++i) {
      T acc = zero;
      for (int v = a.push(str[i - 1]); v > 1; v = a.t[v].series) {
        const auto &x = a.t[v];
        best[v] = dp[i - a.t[x.series].len - x.diff];
        if (x.diff == a.t[x.link].diff)
          best[v] = merge(best[v], best[x.link]);
        acc = merge(acc, best[v]);
      }
      dp[i] = lift(acc, i);
    }
    return dp;
  }
  static int count_parts(std::string_view s, int mod = 1000000007) {
    assert(mod > 0);
    return partition_dp(
               s, 1 % mod, 0,
               [mod](int a, int b) { return int((a + 0LL + b) % mod); },
               [](int x, int) { return x; })
        .back();
  }

  static int min_parts(std::string_view str) {
    return partition_dp(
               str, 0, int(str.size() + 1),
               [](int x, int y) { return std::min(x, y); },
               [](int x, int) { return x + 1; })
        .back();
  }
};

} // namespace cp
