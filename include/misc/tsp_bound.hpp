#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <tuple>
#include <utility>
#include <vector>
#include "tsp_edges.hpp"

// 最小 1 树与 Held–Karp 下界 · 多轮生成树计算
// 通过顶点势惩罚度数偏差，反复求最小 1 树获得旅行商下界。
// 对称完全图至少三个点。返回下界和顶点势，不能当作可行路线。
// 参考并致谢 hitonanode/cplib-cpp/tsp/held_karp.hpp
// 参考并致谢 hitonanode/cplib-cpp/tsp/minimum_one_tree.hpp
namespace cp {
template <class T, class DistanceMatrix>
std::pair<T, std::vector<int>> minimum_one_tree(const DistanceMatrix &dist, const std::vector<T> &pi) {

    assert(dist.n() > 2);
    std::vector<T> dp(dist.n(), std::numeric_limits<T>::max());
    std::vector<int> prv(dist.n(), -1);
    std::vector<int> used(dist.n());

    auto fix_v = [&](int x) -> void {
        dp.at(x) = std::numeric_limits<T>::max();
        used.at(x) = 1;
        for (auto [y, d] : dist.adjacents(x)) {
            if (used.at(y))
                continue;
            if (T len = pi.at(x) + pi.at(y) + d; len < dp.at(y))
                dp.at(y) = len, prv.at(y) = x;
        }
    };

    T W = T();
    std::vector<int> V(dist.n(), -2);

    fix_v(0);
    for (int t = 0; t < dist.n() - 1; ++t) {
        int i = std::min_element(dp.cbegin(), dp.cend()) - dp.cbegin();
        W += dp.at(i);
        ++V.at(i);
        ++V.at(prv.at(i));
        fix_v(i);
    }

    T wlo = T();
    int ilo = -1, jlo = -1;
    for (int i = 0; i < dist.n(); ++i) {
        if (V.at(i) != -1)
            continue;
        T tmp = T();
        int jtmp = -1;
        for (auto [j, d] : dist.adjacents(i)) {
            if (prv.at(i) == j or prv.at(j) == i or i == j)
                continue;
            if (T len = pi.at(i) + pi.at(j) + d; jtmp == -1 or tmp > len)
                tmp = len, jtmp = j;
        }
        if (jtmp != -1 and (ilo == -1 or wlo < tmp))
            wlo = tmp, ilo = i, jlo = jtmp;
    }
    ++V.at(ilo);
    ++V.at(jlo);

    W += wlo - std::accumulate(pi.cbegin(), pi.cend(), T()) * 2;

    return {W, V};
}

template <class DistanceMatrix> auto held_karp_lower_bound(const DistanceMatrix &dist) {
    using T = decltype((*dist.adjacents(0).begin()).second);

    std::vector<T> best_pi(dist.n()), pi(dist.n());
    std::vector<int> V;
    T W;
    std::tie(W, V) = minimum_one_tree(dist, pi);
    if (std::count(V.cbegin(), V.cend(), 0) == dist.n())
        return std::make_pair(W, pi);

    std::vector<int> lastV = V;

    T BestW = W;
    const int initial_period = (dist.n() + 1) / 2;
    bool is_initial_phase = true;
    int period = initial_period;

    const auto sparse_subgraph = build_adjacent_info(dist, 50);

    for (long long t0 = 1; t0 > 0; period /= 2, t0 /= 2) {
        for (int p = 1; t0 > 0 and p <= period; ++p) {
            for (int i = 0; i < dist.n(); ++i) {
                if (V.at(i) != 0)
                    pi.at(i) += t0 * (7 * V.at(i) + 3 * lastV.at(i)) / 10;
            }
            std::swap(lastV, V);
            std::tie(W, V) = minimum_one_tree(sparse_subgraph, pi);
            if (std::count(begin(V), begin(V) + dist.n(), 0) == dist.n())
                return std::make_pair(minimum_one_tree(dist, pi).first, pi);
            if (W > BestW) {
                BestW = W;
                best_pi = pi;
                if (is_initial_phase)
                    t0 *= 2;
                if (p == period)
                    period = std::min(period * 2, initial_period);

            } else if (is_initial_phase and p > period / 2) {
                is_initial_phase = false;
                p = 0;
                t0 = 3 * t0 / 4;
            }
        }
    }
    BestW = minimum_one_tree(dist, best_pi).first;
    return std::make_pair(BestW, best_pi);
}
} // namespace cp
