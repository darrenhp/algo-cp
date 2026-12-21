#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

namespace cp {

// 归并树 · O(log² n)
// 参考并致谢 hitonanode/cplib-cpp/segmenttree/merge_sort_tree.hpp
// 从 0 开始，区间 [l,r)。count_less 严格小于，count_leq 包含相等项。
// cp::MergeSortTree<int> s({3, 1, 3, 2});
// assert(s.count_less(0, 4, 3) == 2 && s.count_leq(0, 3, 3) == 3);
// 参考 https://codeforces.com/contest/1288/submission/68865506
template <typename T> struct MergeSortTree {
    int N;
    std::vector<std::vector<T>> x;
    MergeSortTree() = default;
    MergeSortTree(const std::vector<T> &vec) : N(vec.size()) {
        x.resize(N * 2);
        for (int i = 0; i < N; i++)
            x[N + i] = {vec[i]};
        for (int i = N - 1; i; i--) {
            std::merge(x[i * 2].begin(), x[i * 2].end(), x[i * 2 + 1].begin(), x[i * 2 + 1].end(),
                       std::back_inserter(x[i]));
        }
    }
    int count_less(int l, int r, T query) const {
        l += N;
        r += N;
        int ret = 0;
        while (l < r) {
            if (l & 1) {
                ret += std::lower_bound(x[l].begin(), x[l].end(), query) - x[l].begin();
                l++;
            }
            if (r & 1) {
                r--;
                ret += std::lower_bound(x[r].begin(), x[r].end(), query) - x[r].begin();
            }
            l >>= 1;
            r >>= 1;
        }
        return ret;
    }
    int count_leq(int l, int r, T query) const {
        l += N;
        r += N;
        int ret = 0;
        while (l < r) {
            if (l & 1) {
                ret += std::upper_bound(x[l].begin(), x[l].end(), query) - x[l].begin();
                l++;
            }
            if (r & 1) {
                r--;
                ret += std::upper_bound(x[r].begin(), x[r].end(), query) - x[r].begin();
            }
            l >>= 1;
            r >>= 1;
        }
        return ret;
    }
    int count_greater(int begin, int end, T query) const {
        int tot = std::max(0, std::min(end, N) - std::max(begin, 0));
        return tot - count_leq(begin, end, query);
    }
    int count_geq(int begin, int end, T query) const {
        int tot = std::max(0, std::min(end, N) - std::max(begin, 0));
        return tot - count_less(begin, end, query);
    }

    template <class OStream> friend OStream &operator<<(OStream &os, const MergeSortTree &clt) {
        os << '[';
        for (int i = 0; i < clt.N; i++)
            os << clt.x[clt.N + i][0] << ',';
        return os << ']';
    }
};

}
