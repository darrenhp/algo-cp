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
  // 分组转移，best 需保留上一轮值
  static int min_parts(std::string_view str) {
    Eertree a;
    int n = str.size();
    std::vector<int> dp(n + 1, n + 1), best(n + 2);
    dp[0] = 0;
    for (int i = 1; i <= n; ++i) {
      for (int v = a.push(str[i - 1]); v > 1; v = a.t[v].series) {
        auto &x = a.t[v];
        best[v] = dp[i - a.t[x.series].len - x.diff];
        if (x.diff == a.t[x.link].diff)
          best[v] = std::min(best[v], best[x.link]);
        dp[i] = std::min(dp[i], best[v] + 1);
      }
    }
    return dp[n];
  }
};

} // namespace cp
