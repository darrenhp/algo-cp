#pragma once
#include <algorithm>
#include <cmath>
#include <concepts>
#include <functional>
#include <numeric>
#include <utility>
#include <vector>

// 基多面体上的线性优化 · 排序 O(n log n)，另加 n 次回调
// 按目标系数排序，依次让每个坐标达到可行上界。总和约束用于检查可行性。
// 回调返回该坐标的新值。最后一个参数为真时最小化。
// 参考并致谢 hitonanode/cplib-cpp/combinatorial_opt/basepolyhedron.hpp
namespace cp {
template <typename Tvalue> struct BasePolyhedron {
    using Tfunc = std::function<Tvalue(int, const std::vector<Tvalue> &)>;
    static constexpr Tvalue EPS = std::floating_point<Tvalue> ? Tvalue(1e-10) : Tvalue(0);
    int N;
    std::vector<Tvalue> c;
    Tfunc maximize_xi;
    Tvalue xsum;
    bool minimize;

    Tvalue fun;
    std::vector<Tvalue> x;
    bool infeasible;

    void _init(const std::vector<Tvalue> &c_, Tfunc q_, Tvalue xsum_, Tvalue xlowerlimit,
               bool minimize_) {
        N = c_.size();
        c = c_;
        maximize_xi = q_;
        xsum = xsum_;
        minimize = minimize_;
        fun = 0;
        x.assign(N, xlowerlimit);
        infeasible = false;
    }

    void _solve() {
        std::vector<std::pair<Tvalue, int>> c2i(N);
        for (int i = 0; i < N; i++)
            c2i[i] = std::make_pair(c[i], i);

        std::sort(c2i.begin(), c2i.end());
        if (!minimize)
            std::reverse(c2i.begin(), c2i.end());
        for (const auto &p : c2i) {
            const int i = p.second;
            x[i] = maximize_xi(i, x);
        }
        Tvalue error = std::accumulate(x.begin(), x.end(), Tvalue(0)) - xsum;
        if (error > EPS or -error > EPS) {
            infeasible = true;
        } else {
            for (int i = 0; i < N; i++)
                fun += x[i] * c[i];
        }
    }

    BasePolyhedron(const std::vector<Tvalue> &c_, Tfunc q_, Tvalue xsum_, Tvalue xlowerlimit,
                   bool minimize_) {
        _init(c_, q_, xsum_, xlowerlimit, minimize_);
        _solve();
    }
};
} // namespace cp
