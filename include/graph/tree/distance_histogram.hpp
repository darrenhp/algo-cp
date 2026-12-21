#ifndef CPG_DISTANCE_HISTOGRAM
#define CPG_DISTANCE_HISTOGRAM
#include "../detail/distance_split.hpp"
// 树上距离直方图 · O(n log² n)
// 一次统计无权树中所有距离对应的无序点对数量。
// 顶点从 0 开始编号。
namespace cp {
struct DistanceHistogram : detail::DistanceSplit {
    using DistanceSplit::DistanceSplit;
    void reset(int vertices) { *this = DistanceHistogram(vertices); }
    static std::vector<W> square(const std::vector<int> &a) {
        int m = a.size();
        std::vector<W> ans(2 * m - 1);
        if (m <= 48) {
            for (int i = 0; i < m; i++)
                for (int j = 0; j < m; j++) ans[i + j] += W(a[i]) * a[j];
            return ans;
        }
        int h = 1;
        while (h < 2 * m - 1) h *= 2;
        auto calc = [&](int mod) {
            auto v = a;
            v.resize(h);
            ntt(v, mod, false);
            for (int &x : v) x = W(x) * x % mod;
            ntt(v, mod, true);
            return v;
        };
        auto x = calc(P), y = calc(Q);
        static const W inv = power(P, Q - 2, Q);
        for (int i = 0; i < 2 * m - 1; i++)
            ans[i] = x[i] + ((y[i] - x[i] + 2LL * Q + Q) * inv % Q) * P;
        return ans;
    }
    std::vector<W> work() const {
        std::vector<W> ans(n);
        groups([&](const Group &a, int start, int h, int sign) {
            if (!h) return;
            std::vector<int> count(h + 1);
            for (int i = start; i < (int)a.size(); i++) ++count[a[i].second];
            auto conv = square(count);
            for (int d = 1; d < n && d < (int)conv.size(); d++) ans[d] += sign * conv[d];
        });
        for (auto &x : ans) x /= 2;
        return ans;
    }
};
}
#endif
