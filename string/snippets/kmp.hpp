#pragma once
#include <cassert>
#include <string>
#include <string_view>
#include <vector>

namespace cp {

template <class S> std::vector<int> prefix_function(const S &s) {
  std::vector<int> p(s.size());
  for (int i = 1; i < (int)s.size(); ++i) {
    int j = p[i - 1];
    while (j && s[i] != s[j]) j = p[j - 1];
    p[i] = j + (s[i] == s[j]);
  }
  return p;
}
struct KMP {
  std::string pattern;
  std::vector<int> pi;
  explicit KMP(std::string_view p) : pattern(p), pi(prefix_function(pattern)) {}
  // 接受状态也可继续转移，保留重叠匹配
  int step(int j, char c) const {
    while (j && (j == (int)pattern.size() || pattern[j] != c)) j = pi[j - 1];
    return j + (j < (int)pattern.size() && pattern[j] == c);
  }
  // 每读一个字符报告当前匹配长度，返回末状态。空模式的起点 0 由调用者处理。
  template <class Visit> int scan(std::string_view s, Visit visit, int j = 0) const {
    assert(0 <= j && j <= (int)pattern.size());
    for (char c : s) visit(j = step(j, c));
    return j;
  }
  std::vector<int> find_all(std::string_view s) const {
    std::vector<int> ans; if (pattern.empty()) ans.push_back(0);
    int i = 0;
    scan(s, [&](int j) {
      ++i;
      if (j == (int)pattern.size()) ans.push_back(i - j);
    });
    return ans;
  }
  // f[k] 为模式长度 k 的前缀在任意文本中的出现次数，包含重叠。
  std::vector<int> counts(std::string_view text) const {
    std::vector<int> f(pattern.size() + 1); f[0] = 1;
    scan(text, [&](int j) { ++f[j]; });
    for (int i = pattern.size(); i; --i) f[pi[i - 1]] += f[i];
    return f;
  }
  std::vector<int> counts() const {
    int n = pattern.size();
    std::vector<int> f(n + 1, 1);
    for (int i = n; i; --i) f[pi[i - 1]] += f[i];
    return f;
  }
};

} // namespace cp
