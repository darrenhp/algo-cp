#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <initializer_list>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

// 固定块的带权倍增。weight 接收读入字符后的状态，累加值须能用 Count 表示。
template <class Count = long long> class BlockJump {
  using Row = std::vector<std::pair<int, Count>>;
  std::vector<Row> powers;
  void square() {
    const auto &a = powers.back();
    Row b;
    b.reserve(a.size());
    for (const auto &[u, x] : a) b.emplace_back(a[u].first, x + a[u].second);
    powers.push_back(std::move(b));
  }

public:
  template <class DFA, class Weight>
  BlockJump(const DFA &dfa, std::string_view block, Weight weight) {
    Row a(dfa.states());
    for (int v = 0; v < dfa.states(); ++v) {
      int u = v;
      Count sum{};
      for (char c : block) {
        u = dfa.step(u, c);
        sum += weight(u);
      }
      a[v] = {u, sum};
    }
    powers.push_back(std::move(a));
  }
  // 返回 {终态, 新增权值}。按需缓存各层，允许多次从不同状态出发。
  std::pair<int, Count> apply(std::uint64_t copies, int v = 0) {
    assert(0 <= v && v < (int)powers.front().size());
    Count sum{};
    for (int j = 0; copies; ++j, copies >>= 1) if (copies & 1) {
      while ((int)powers.size() <= j) square();
      const auto &[u, x] = powers[j][v];
      sum += x;
      v = u;
    }
    return {v, sum};
  }
};


template <int Sigma = 26, int Base = 'a'> struct KmpDfa {
  std::vector<std::array<int, Sigma>> go;
  int states() const { return size(); }
  static constexpr int sigma = Sigma, offset = Base;
  int step_code(int v, int c) const {
    assert(0 <= c && c < Sigma);
    return go[v][c];
  }
  int size() const { return go.size(); }
  static int code(unsigned char ch) {
    int c = ch - Base;
    assert(0 <= c && c < Sigma);
    return c;
  }
  explicit KmpDfa(std::string_view s) : go(s.size() + 1) {
    for (int i = 0; i < (int)s.size(); ++i) {
      int c = code(s[i]), f = go[i][c];
      go[i][c] = i + 1;
      go[i + 1] = go[f];
    }
  }
  int step(int state, char ch) const { return go[state][code(ch)]; }

  // 与 AC 的 layers 使用同一回调约定。wildcard=-1 表示所有字符均为字面量。
  template <class T, class Relax>
  std::vector<T> layers(std::string_view text, std::vector<T> f, T zero, Relax relax,
                        int wildcard = '?') const {
    assert(f.size() == go.size());
    std::vector<T> g(size());
    for (int i = 0; i < (int)text.size(); ++i) {
      std::ranges::fill(g, zero);
      bool any = (unsigned char)text[i] == wildcard;
      int l = any ? 0 : code(text[i]), r = any ? Sigma : l + 1;
      for (int v = 0; v < size(); ++v)
        for (int c = l; c < r; ++c) {
          int u = go[v][c];
          relax(i, v, c, u, f[v], g[u]);
        }
      f.swap(g);
    }
    return f;
  }
  // 每个 wildcard 独立替换为任意字母，允许重叠命中。空模式出现 n+1 次。
  int max_matches(std::string_view text, int wildcard = '?') const {
    int m = (int)go.size() - 1;
    if (!m) return (int)text.size() + 1;
    std::vector<int> f(size(), -1); f[0] = 0;
    f = layers(text, std::move(f), -1, [m](int, int, int, int u, int x, int &y) {
      if (x >= 0) y = std::max(y, x + (u == m));
    }, wildcard);
    return std::ranges::max(f);
  }
};

// 每轮选一个片段，逐字符累加到达状态的非负权值。相同选项分别计数。
template <class DFA> class KmpChoiceDP {
  using Result = std::pair<long long, int>;
  DFA dfa;
  std::vector<int> reward;
  int mod;
  std::vector<Result> f, g;
  void relax(Result &best, long long score, int ways) const {
    if (score > best.first) best = {score, ways};
    else if (score == best.first) best.second = (best.second + 0LL + ways) % mod;
  }

public:
  KmpChoiceDP(DFA a, std::vector<int> weight, int mod = 998244353)
      : dfa(std::move(a)), reward(std::move(weight)), mod(mod),
        f(dfa.states(), {-1, 0}), g(f.size()) {
    assert(mod > 0 && reward.size() == f.size());
    for (int x : reward) assert(x >= 0);
    f[0] = {0, 1 % mod};
  }
  void push(std::initializer_list<std::string_view> choices) {
    std::ranges::fill(g, Result{-1, 0});
    for (int v = 0; v < dfa.states(); ++v) if (f[v].first >= 0) {
      for (auto text : choices) {
        auto [score, ways] = f[v];
        int u = v;
        for (char c : text) {
          u = dfa.step(u, c);
          score += reward[u];
        }
        relax(g[u], score, ways);
      }
    }
    f.swap(g);
  }
  Result best() const {
    Result ans{-1, 0};
    for (auto [score, ways] : f) relax(ans, score, ways);
    return ans;
  }
};
} // namespace cp
