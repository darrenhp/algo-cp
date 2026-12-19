#pragma once
#include <algorithm>
#include <cassert>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {
// PAM 为字符型 Eertree。交错串 [2l,2r) 回文等价于 a[l,r) == reverse(b[l,r))。
template <class PAM> struct PairedPalindrome {
  using Cuts = std::vector<std::pair<int, int>>;
  static std::string weave(std::string_view a, std::string_view b) {
    assert(a.size() == b.size());
    std::string s; s.reserve(2 * a.size());
    for (int i = 0; i < (int)a.size(); ++i) {
      s += a[i]; s += b[i];
    }
    return s;
  }
  // 将串划成偶数个非空块，要求首尾对应的块内容相同。空串按零块计一种。
  static int count_mirrored(std::string_view s, int mod = 1000000007) {
    assert(mod > 0);
    if (s.size() % 2) return 0;
    int n = s.size() / 2;
    std::string b(s.substr(n));
    std::reverse(b.begin(), b.end());
    return PAM::partition_dp(weave(s.substr(0, n), b), 1 % mod, 0,
      [mod](int x, int y) { return int((x + 0LL + y) % mod); },
      [](int x, int i) { return i % 2 ? 0 : x; }).back();
  }
  // 用最少的不相交区间翻转把 b 变为 a。返回零下标半开区间，无解返回 nullopt。
  static std::optional<Cuts> reversals(std::string_view a, std::string_view b) {
    if (a.size() != b.size()) return std::nullopt;
    int n = a.size(), inf = n + 1;
    using State = std::pair<int, int>; // 费用、当前前缀长度（按原串计）
    std::vector<int> prev(n + 1);
    auto dp = PAM::partition_dp(weave(a, b), State{0, 0}, State{inf, 0},
      [](State x, State y) { return std::min(x, y); },
      [&](State best, int i, const std::vector<State> &f) -> State {
        if (i % 2) return {inf, 0};
        int r = i / 2;
        if (a[r - 1] == b[r - 1] && f[i - 2].first <= best.first) {
          prev[r] = r - 1;
          return {f[i - 2].first, r};
        }
        if (best.first >= inf) return {inf, 0};
        prev[r] = best.second;
        return {best.first + 1, r};
      });
    if (dp.back().first >= inf) return std::nullopt;
    Cuts cuts;
    for (int r = n; r; r = prev[r])
      if (dp[2 * r].first > dp[2 * prev[r]].first) cuts.emplace_back(prev[r], r);
    std::reverse(cuts.begin(), cuts.end());
    return cuts;
  }
};
} // namespace cp
