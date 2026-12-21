#pragma once
#ifndef CP_STRING_SAM_HPP
#include "sam.hpp"
#endif
#include <cassert>
#include <string>
#include <utility>
#include <vector>

// 模式串区间 [l,r) 和文档编号区间 [L,R) 均从 0 开始。
namespace cp {
// 仅索引文档，不把查询源串加入广义 SAM。编号和区间均从零开始。
template <class SAM = cp::SuffixAutomaton<>> class DocumentIndex {
public:
  struct Hit {
    int id = -1, count = 0;
  };

private:
  static Hit empty() { return {}; }
  static Hit better(Hit a, Hit b) {
    if (a.count != b.count) return a.count > b.count ? a : b;
    return a.id < b.id ? a : b;
  }
  static Hit accumulate(Hit a, Hit b) {
    if (!a.count) return b;
    if (!b.count) return a;
    assert(a.id == b.id);
    return {a.id, a.count + b.count};
  }
  using Seg = cp::MergeSegTree<Hit, better, empty, accumulate>;
  SAM sam;
  cp::LinkTree tree;
  Seg seg;
  std::vector<int> root;
  std::vector<typename SAM::Match> matches;

public:
  explicit DocumentIndex(const std::vector<std::string> &docs) : seg(docs.size()) {
    int total = 0;
    for (const auto &s : docs) total += s.size();
    sam.reserve(total);
    for (int i = 0; i < (int)docs.size(); ++i) {
      auto ids = sam.insert(docs[i]);
      root.resize(sam.size());
      for (int v : ids) seg.add(root[v], i, Hit{i, 1});
    }
    tree = cp::LinkTree(sam);
    root.resize(sam.size());
    tree.fold_up(root, [&](int a, int b) { return seg.merge(a, b); });
  }
  int size() const { return seg.size(); }
  // 可反复更换查询源串。仅保留每个位置匹配到的状态和长度。
  void scan(const std::string &s) { matches = sam.match(s); }

  // 查询源串 [l,r) 在文档 [L,R) 中出现最多的文档。平局取最小编号。
  Hit query(int l, int r, int L, int R) const {
    assert(0 <= l && l < r && r <= (int)matches.size());
    assert(0 <= L && L < R && R <= size());
    auto [v, len] = matches[r - 1];
    if (len < r - l) return {L, 0};
    int u = tree.locate(sam, v, r - l);
    Hit best = seg.prod(root[u], L, R);
    return best.count ? best : Hit{L, 0};
  }
};
}
