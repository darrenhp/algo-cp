#pragma once
#include <cassert>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {
// 配合 sam.hpp 使用。SAM 必须只插入一条文本，构造索引后不可再修改。
// 以模板参数传入 SAM 和位置线段树，避免绑定全局对象。
template <class SAM, class Seg> struct RangeSuccessor {
  const SAM &sam;
  Seg seg;
  std::vector<int> root;
  RangeSuccessor(const SAM &a, const std::vector<int> &ids, Seg tree)
      : sam(a), seg(std::move(tree)), root(a.size()) {
    static_assert(SAM::sigma > 0, "requires a dense ordered alphabet");
    assert(seg.size() == (int)ids.size());
    for (int i = 0; i < (int)ids.size(); ++i) seg.set(root[ids[i]], i, 1);
    auto order = sam.order();
    for (int i = sam.size() - 1; i; --i) {
      int v = order[i], p = sam.link(v);
      root[p] = seg.merge(root[p], root[v]);
    }
  }
  // 该状态代表的长度 len 的串在 [l,r) 内完整出现几次。
  int count(int v, int len, int l, int r) const {
    assert(0 <= l && l <= r && r <= seg.size());
    assert(v > 0 && sam.len(sam.link(v)) < len && len <= sam.len(v));
    return len > r - l ? 0 : seg.prod(root[v], l + len - 1, r);
  }
  // 返回严格大于 x 的最小非空子串，无解返回空串。x 使用与 SAM 相同的字母表。
  std::string next(int l, int r, std::string_view x) const {
    assert(0 <= l && l <= r && r <= seg.size());
    std::vector<int> path{0};
    for (char ch : x) {
      int u = sam.go(path.back(), ch);
      if (u < 0 || (int)path.size() >= r - l) break;
      path.push_back(u);
    }
    // 尽量晚地变大。同一前缀下取最小可行字符，后面无需再接字符。
    for (int i = (int)path.size() - 1; i >= 0; --i) {
      int c = i == (int)x.size() ? 0 : SAM::code(x[i]) + 1;
      for (; c < SAM::sigma; ++c) {
        int u = sam.next(path[i], c);
        if (u >= 0 && count(u, i + 1, l, r))
          return std::string(x.substr(0, i)) + char(SAM::offset + c);
      }
    }
    return {};
  }
};
} // namespace cp
