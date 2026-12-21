#pragma once
#include <cassert>
#include <string>
#include <string_view>
#include <utility>

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {
// Index 可用 cp::SA。左右扩展均不包含额外的分隔符。
template <class Index> struct BidirectionalLCE {
  Index fwd, rev;
  explicit BidirectionalLCE(std::string_view s)
      : fwd(Index::sais(s)), rev(Index::sais(std::string(s.rbegin(), s.rend()))) {
    fwd.build_linear_rmq();
    rev.build_linear_rmq();
  }
  int size() const { return fwd.size(); }
  int lcp(int i, int j) const { return fwd.lcp(i, j); }
  // 比较 s[0,i) 与 s[0,j) 的公共后缀。
  int lcs(int i, int j) const { return rev.lcp(size() - i, size() - j); }
  bool period(int l, int r, int p) const {
    assert(0 <= l && l <= r && r <= size());
    return 0 < p && p <= r - l && lcp(l, l + p) >= r - l - p;
  }
  // 包含 [i,j)、周期为 j-i 的极大半开区间，不保证周期最小。
  std::pair<int, int> extend(int i, int j) const {
    assert(0 <= i && i < j && j <= size());
    return {i - lcs(i, j), j + lcp(i, j)};
  }
};
}
