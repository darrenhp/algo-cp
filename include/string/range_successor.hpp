#pragma once
#include <algorithm>
#include <cassert>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {
// 配合 sam.hpp 使用。SAM 必须只插入一条文本，构造索引后不可再修改。
// 以模板参数传入 SAM 和位置线段树，避免绑定全局对象。
template <class SAM, class Seg> struct EndposIndex {
  const SAM &sam;
  decltype(auto) topo() const {
    if constexpr (requires { sam.order_view(); }) return sam.order_view();
    else return sam.order();
  }
  Seg seg;
  std::vector<int> root;
  EndposIndex(const SAM &a, const std::vector<int> &ids, Seg tree)
      : sam(a), seg(std::move(tree)), root(a.size()) {
    assert(seg.size() == (int)ids.size());
    for (int i = 0; i < (int)ids.size(); ++i) seg.set(root[ids[i]], i, 1);
    const auto &order = topo();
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
  // 为每个非空状态取一个代表串的结束位置。位置从零开始。
  int first_end(int v) const {
    assert(v > 0 && v < sam.size());
    return seg.max_right(root[v], 0, [](int cnt) { return cnt == 0; });
  }
  // 最长重复包含链。相邻两项中，前一串在后一串中至少出现两次，可重叠。
  // 返回一组代表子串的 [l,r)，各区间不保证物理嵌套。
  std::vector<std::pair<int, int>> repetition_chain() const {
    int n = sam.size(), best = 0;
    std::vector<int> depth(n), tail(n);
    for (int v : topo()) if (v) {
      int p = sam.link(v), u = tail[p];
      depth[v] = depth[p]; tail[v] = u;
      // u 已在 v 的末尾出现，只需在去掉末字符的前缀中再找一次。
      int e = first_end(v);
      if (!u || count(u, sam.len(u), e + 1 - sam.len(v), e)) {
        ++depth[v]; tail[v] = v;
        if (depth[v] > depth[best]) best = v;
      }
    }
    std::vector<std::pair<int, int>> chain;
    for (int v = best; v; v = tail[sam.link(v)]) {
      int r = first_end(v) + 1;
      chain.emplace_back(r - sam.len(v), r);
    }
    std::ranges::reverse(chain);
    return chain;
  }
};

template <class SAM, class Seg> struct RangeSuccessor : EndposIndex<SAM, Seg> {
  using Base = EndposIndex<SAM, Seg>;
  using Base::sam;
  using Base::seg;
  using Base::count;
  RangeSuccessor(const SAM &a, const std::vector<int> &ids, Seg tree)
      : Base(a, ids, std::move(tree)) {
    static_assert(SAM::sigma > 0, "requires a dense ordered alphabet");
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
}
