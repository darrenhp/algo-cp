#ifndef CPG_GRAPH_MANHATTAN_MST_HPP
#define CPG_GRAPH_MANHATTAN_MST_HPP
// 参考并致谢 hitonanode/cplib-cpp/graph/manhattan_mst.hpp
#include <algorithm>
#include <cassert>
#include <map>
#include <numeric>
#include <tuple>
#include <vector>

// 参考 https://judge.yosupo.jp/problem/manhattanmst,
// 曼哈顿最小生成树 · O(n log n)
// 通过平面扫描筛出线性数量的候选边。
// 输入元素从 0 开始编号。
namespace cp {
template <typename T>
std::vector<std::tuple<T, int, int>> manhattan_mst(std::vector<T> xs, std::vector<T> ys) {
    const int n = xs.size();
    std::vector<int> idx(n);
    std::ranges::iota(idx, 0);
    std::vector<std::tuple<T, int, int>> ret;
    for (int s = 0; s < 2; s++) {
        for (int t = 0; t < 2; t++) {
            auto cmp = [&](int i, int j) { return xs[i] + ys[i] < xs[j] + ys[j]; };
            std::ranges::sort(idx, cmp);
            std::map<T, int> sweep;
            for (int i : idx) {
                for (auto it = sweep.lower_bound(-ys[i]); it != sweep.end(); it = sweep.erase(it)) {
                    int j = it->second;
                    if (xs[i] - xs[j] < ys[i] - ys[j]) break;
                    ret.emplace_back(std::abs(xs[i] - xs[j]) + std::abs(ys[i] - ys[j]), i, j);
                }
                sweep[-ys[i]] = i;
            }
            std::swap(xs, ys);
        }
        for (auto &x : xs) x = -x;
    }
    std::ranges::sort(ret);
    return ret;
}
}
#endif
