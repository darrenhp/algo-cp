#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <vector>
#include "../lazy_segtree.hpp"
#include "../actions.hpp"

// 排列树与连续值域分解 · O(n log n)
// 维护以当前位置结尾的子数组极差与长度差，寻找可合并的最短后缀。递增和递减节点允许连续合并。
// 非空排列从 0 编号。位置 [l,r)，值域 [from,to]，通过 root 访问根。
// 参考并致谢 hitonanode/cplib-cpp/other_algorithms/permutation_tree.hpp
namespace cp {
struct PermutationTree {
    enum NodeType {
        JoinAsc,
        JoinDesc,
        Cut,
        Leaf,
        None,
    };
    struct Node {
        NodeType tp;
        int l, r;
        int from, to;
        int par_id = -1;
        std::vector<int> child;
        int size() const { return r - l; }
        template <class OStream> friend OStream &operator<<(OStream &os, const Node &n) {
            os << "[[" << n.l << ',' << n.r << ")(ch:";
            for (auto i : n.child)
                os << i << ',';
            return os << ")(tp=" << n.tp << ")]";
        }
    };

    int root;
    std::vector<Node> nodes;

  private:
    void add_child(int par_id, int chid) {
        nodes[par_id].child.push_back(chid);
        nodes[par_id].l = std::min(nodes[par_id].l, nodes[chid].l);
        nodes[par_id].r = std::max(nodes[par_id].r, nodes[chid].r);
        nodes[par_id].from = std::min(nodes[par_id].from, nodes[chid].from);
        nodes[par_id].to = std::max(nodes[par_id].to, nodes[chid].to);
    }

  public:
    explicit PermutationTree(const std::vector<int> &A) : root(-1) {
        assert(!A.empty());
        LazySegTree<AddMinCountAction<int>> seg(
            std::vector<AddMinCountAction<int>::S>(A.size(), {0, 1}));

        std::vector<int> hi{-1}, lo{-1};
        std::vector<int> st;
        for (int i = 0; i < int(A.size()); ++i) {
            while (hi.back() >= 0 and A[i] > A[hi.back()]) {
                seg.apply(hi[hi.size() - 2] + 1, hi.back() + 1, A[i] - A[hi.back()]);
                hi.pop_back();
            }
            hi.push_back(i);
            while (lo.back() >= 0 and A[i] < A[lo.back()]) {
                seg.apply(lo[lo.size() - 2] + 1, lo.back() + 1, A[lo.back()] - A[i]);
                lo.pop_back();
            }
            lo.push_back(i);

            int h = nodes.size();
            nodes.push_back({NodeType::Leaf, i, i + 1, A[i], A[i], -1, std::vector<int>{}});

            while (true) {
                NodeType join_tp = NodeType::None;
                if (!st.empty() and nodes[st.back()].to + 1 == nodes[h].from)
                    join_tp = JoinAsc;
                if (!st.empty() and nodes[h].to + 1 == nodes[st.back()].from)
                    join_tp = JoinDesc;

                if (!st.empty() and join_tp != NodeType::None) {
                    const Node &vtp = nodes[st.back()];

                    if (join_tp == vtp.tp) {

                        add_child(st.back(), h);
                        h = st.back();
                        st.pop_back();
                    } else {

                        int j = st.back();
                        nodes.push_back(
                            {join_tp, nodes[j].l, nodes[j].r, nodes[j].from, nodes[j].to, -1, {j}});
                        st.pop_back();
                        add_child(nodes.size() - 1, h);
                        h = nodes.size() - 1;
                    }
                } else if (!st.empty() && seg.prod(0, i + 1 - nodes[h].size()).min == 0) {

                    int l = nodes[h].l, r = nodes[h].r, to = nodes[h].to, from = nodes[h].from;
                    nodes.push_back({NodeType::Cut, l, r, from, to, -1, {h}});
                    h = nodes.size() - 1;
                    do {
                        add_child(h, st.back());
                        st.pop_back();
                    } while (nodes[h].to - nodes[h].from + 1 != nodes[h].size());
                    std::reverse(nodes[h].child.begin(), nodes[h].child.end());
                } else {
                    break;
                }
            }
            st.push_back(h);
            seg.apply(0, i + 1, -1);
        }
        assert(st.size() == 1);

        for (int i = 0; i < int(nodes.size()); i++) {
            for (auto ch : nodes[i].child)
                nodes[ch].par_id = i;
        }

        root = st[0];
    }
};
} // namespace cp
