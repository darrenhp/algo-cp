#pragma once
#include <algorithm>
#include <limits>
#include <tuple>
#include <utility>
#include <vector>

// 旅行商距离矩阵与候选边 · 稠密图 O(n²)
// 用最小生成树上的最大边估计引入候选边的额外代价，构造稀疏邻接表。
// 顶点从 0 开始，对称完全图，至少三个点。
// 参考并致谢 hitonanode/cplib-cpp/tsp/calc_lkh_alpha.hpp
// 参考并致谢 hitonanode/cplib-cpp/tsp/csr_distance_matrix.hpp
// 参考并致谢 hitonanode/cplib-cpp/tsp/dense_distance_matrix.hpp
// 参考并致谢 hitonanode/cplib-cpp/tsp/mst_edges.hpp
namespace cp {
template <class T> class DenseDistanceMatrix {
    int _n;
    std::vector<T> _d;

  public:
    DenseDistanceMatrix(const std::vector<std::vector<T>> &distance_vecvec)
        : _n(distance_vecvec.size()) {
        _d.reserve(n() * n());
        for (const auto &vec : distance_vecvec)
            _d.insert(end(_d), begin(vec), end(vec));
    }

    template <class U> void apply_pi(const std::vector<U> &pi) {
        for (int i = 0; i < n(); ++i) {
            for (int j = 0; j < n(); ++j)
                _d.at(i * n() + j) += pi.at(i) + pi.at(j);
        }
    }

    int n() const noexcept { return _n; }

    T dist(int s, int t) const { return _d.at(s * n() + t); }
    T operator()(int s, int t) const { return dist(s, t); }

    struct AdjacentsSequence {
        const DenseDistanceMatrix *ptr;
        int from;
        struct Iterator {
            const DenseDistanceMatrix *ptr;
            int from;
            int to;
            Iterator operator++() {
                ++to;
                return *this;
            }
            std::pair<int, T> operator*() const { return {to, ptr->dist(from, to)}; }
            bool operator!=(const Iterator &rhs) const {
                return to != rhs.to or ptr != rhs.ptr or from != rhs.from;
            }
        };
        Iterator begin() const { return Iterator{ptr, from, 0}; }
        Iterator end() const { return Iterator{ptr, from, ptr->n()}; }
    };

    AdjacentsSequence adjacents(int from) const { return {this, from}; }
};

template <class DistanceMatrix> std::vector<std::pair<int, int>> mst_edges(const DistanceMatrix &dist) {
    using T = decltype((*dist.adjacents(0).begin()).second);

    if (dist.n() <= 1)
        return {};

    std::vector<T> dp(dist.n(), std::numeric_limits<T>::max());
    std::vector<int> prv(dist.n(), -1);
    std::vector<int> used(dist.n());
    std::vector<std::pair<int, int>> ret(dist.n() - 1);

    for (int t = 0; t < dist.n(); ++t) {
        int x = std::min_element(dp.cbegin(), dp.cend()) - dp.cbegin();
        dp.at(x) = std::numeric_limits<T>::max();
        used.at(x) = 1;
        if (t > 0)
            ret.at(t - 1) = {prv.at(x), x};

        for (auto [y, len] : dist.adjacents(x)) {
            if (!used.at(y) and len < dp.at(y))
                dp.at(y) = len, prv.at(y) = x;
        }
    }

    return ret;
}

template <class DistanceMatrix> auto calc_lkh_alpha(const DistanceMatrix &dist) {
    using T = decltype((*dist.adjacents(0).begin()).second);

    std::vector<std::vector<int>> to(dist.n());

    for (auto [s, t] : mst_edges(dist)) {
        to.at(s).push_back(t);
        to.at(t).push_back(s);
    }

    std::vector ret(dist.n(), std::vector<T>(dist.n()));

    for (int s = 0; s < dist.n(); ++s) {
        auto rec = [&](auto &&self, int now, int prv, T hi) -> void {
            ret.at(s).at(now) = dist(s, now) - hi;
            for (int nxt : to.at(now)) {
                if (nxt == prv)
                    continue;
                self(self, nxt, now, std::max(hi, dist(now, nxt)));
            }
        };
        rec(rec, s, -1, T());
    }

    int best_one = -1;
    T longest_2nd_nearest = T();

    for (int one = 0; one < dist.n(); ++one) {
        if (to.at(one).size() != 1)
            continue;
        const int ng = to.at(one).front();
        bool found = false;
        T second_nearest = T();

        for (auto [v, len] : dist.adjacents(one)) {
            if (v == ng)
                continue;
            if (!found) {
                found = true, second_nearest = len;
            } else if (len < second_nearest) {
                second_nearest = len;
            }
        }

        if (found and (best_one < 0 or second_nearest > longest_2nd_nearest))
            best_one = one, longest_2nd_nearest = second_nearest;
    }

    if (best_one != -1) {
        for (auto [v, len] : dist.adjacents(best_one)) {
            if (v == to.at(best_one).front())
                continue;
            ret.at(best_one).at(v) = ret.at(v).at(best_one) = len - longest_2nd_nearest;
        }
    }

    return ret;
}

template <class T> class CsrDistanceMatrix {

    int _rows = 0;
    std::vector<int> begins;
    std::vector<std::pair<int, T>> vals;

  public:
    CsrDistanceMatrix() : CsrDistanceMatrix({}, 0) {}

    CsrDistanceMatrix(const std::vector<std::tuple<int, int, T>> &init, int rows)
        : _rows(rows), begins(rows + 1) {
        std::vector<int> degs(rows);
        for (const auto &p : init)
            ++degs.at(std::get<0>(p));

        for (int i = 0; i < rows; ++i)
            begins.at(i + 1) = begins.at(i) + degs.at(i);

        vals.resize(init.size(), std::make_pair(-1, T()));
        for (auto [i, j, w] : init)
            vals.at(begins.at(i + 1) - (degs.at(i)--)) = {j, w};
    }

    void apply_pi(const std::vector<T> &pi) {
        for (int i = 0; i < n(); ++i) {
            for (auto &[j, d] : adjacents(i))
                d += pi.at(i) + pi.at(j);
        }
    }

    int n() const noexcept { return _rows; }

    struct AdjacentsSequence {
        CsrDistanceMatrix *ptr;
        int from;

        using Iterator = typename std::vector<std::pair<int, T>>::iterator;
        Iterator begin() { return std::next(ptr->vals.begin(), ptr->begins.at(from)); }
        Iterator end() { return std::next(ptr->vals.begin(), ptr->begins.at(from + 1)); }
    };

    struct ConstAdjacentsSequence {
        const CsrDistanceMatrix *ptr;
        const int from;

        using const_iterator = typename std::vector<std::pair<int, T>>::const_iterator;
        const_iterator begin() const { return std::next(ptr->vals.cbegin(), ptr->begins.at(from)); }
        const_iterator end() const { return std::next(ptr->vals.cbegin(), ptr->begins.at(from + 1)); }
    };

    AdjacentsSequence adjacents(int from) { return {this, from}; }

    ConstAdjacentsSequence adjacents(int from) const { return {this, from}; }
    ConstAdjacentsSequence operator()(int from) const { return {this, from}; }
};

template <class DistanceMatrix> auto build_adjacent_info(const DistanceMatrix &dist, int sz) {
    using T = decltype((*dist.adjacents(0).begin()).second);

    const std::vector<std::vector<T>> alpha = calc_lkh_alpha(dist);

    std::vector<std::tuple<int, int, T>> adjacent_edges;

    std::vector<std::tuple<T, T, int>> candidates;
    for (int i = 0; i < dist.n(); ++i) {
        candidates.clear();
        for (auto [j, d] : dist.adjacents(i)) {
            if (i != j)
                candidates.emplace_back(alpha.at(i).at(j), d, j);
        }

        const int final_sz = std::min<int>(sz, candidates.size());
        std::nth_element(candidates.begin(), candidates.begin() + final_sz, candidates.end());

        candidates.resize(final_sz);
        std::sort(candidates.begin(), candidates.end(),
                  [&](const auto &l, const auto &r) { return std::get<1>(l) < std::get<1>(r); });
        for (auto [alpha, dij, j] : candidates)
            adjacent_edges.emplace_back(i, j, dij);
    }
    return CsrDistanceMatrix(adjacent_edges, dist.n());
}
} // namespace cp
