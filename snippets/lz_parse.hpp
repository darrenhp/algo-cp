#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <string_view>
#include <vector>

namespace cp {
// 一条边表示编码一段非空串。distance=0 为字面量，正数为向后引用。
// 支持按位成本和方案恢复。调用者保证给出的引用匹配原串，费用非负且总和适合 long long。
struct LZParse {
  struct Token {
    int distance, length;
    long long cost;
  };
  std::vector<long long> dp;
  std::vector<Token> last;
  template <class Edges>
  LZParse(int n, Edges edges) : dp(n + 1, std::numeric_limits<long long>::max()), last(n + 1) {
    dp[0] = 0;
    for (int i = 0; i < n; ++i) if (i == 0 || last[i].length) {
      edges(i, [&](int d, int len, long long cost) {
        assert(0 <= d && d <= i && 0 < len && len <= n - i && cost >= 0);
        if (cost > std::numeric_limits<long long>::max() - dp[i]) return;
        if (!last[i + len].length || cost < dp[i + len] - dp[i]) {
          dp[i + len] = dp[i] + cost;
          last[i + len] = {d, len, cost};
        }
      });
    }
  }
  bool reachable() const { return dp.size() == 1 || last.back().length != 0; }
  std::vector<Token> tokens() const {
    std::vector<Token> ans;
    for (int i = (int)dp.size() - 1; i;) {
      if (!last[i].length) return {};
      ans.push_back(last[i]);
      i -= last[i].length;
    }
    std::reverse(ans.begin(), ans.end());
    return ans;
  }
  // 小串基线：枚举窗口内所有引用，允许来源与目标重叠。
  template <class Cost>
  static LZParse window(std::string_view s, int w, int min_len, long long literal, Cost cost) {
    assert(w >= 0 && min_len >= 1);
    return LZParse(s.size(), [&](int i, auto emit) {
      emit(0, 1, literal);
      for (int d = 1; d <= std::min(i, w); ++d)
        for (int j = i; j < (int)s.size() && s[j] == s[j - d]; ++j)
          if (j - i + 1 >= min_len) emit(d, j - i + 1, cost(d, j - i + 1));
    });
  }
};
} // namespace cp
