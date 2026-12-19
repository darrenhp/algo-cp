#pragma once
#include "trees.hpp"
#include <utility>

namespace cp {
template <class M = mint> struct Paths {
    using Point = std::pair<int,int>;
    static M ways(Point a, Point b) {
        int x = b.first-a.first, y = b.second-a.second;
        return x < 0 || y < 0 ? M(0) : M::C(x+y,x);
    }
    static M avoid(Point end, std::vector<Point> blocked) {
        blocked.erase(std::remove_if(blocked.begin(), blocked.end(), [&](Point p) {
            return p.first < 0 || p.second < 0 || p.first > end.first || p.second > end.second;
        }), blocked.end());
        std::sort(blocked.begin(), blocked.end());
        blocked.erase(std::unique(blocked.begin(), blocked.end()), blocked.end());
        blocked.push_back(end);
        std::vector<M> dp;
        for (Point p : blocked) {
            M r = ways({0,0},p);
            for (int j = 0; j < int(dp.size()); ++j) r -= dp[j] * ways(blocked[j],p);
            dp.push_back(r);
        }
        return dp.back();
    }
    // lo[x] <= y <= hi[x] in column x; steps right or up.
    static M corridor(int height, const std::vector<int> &lo, const std::vector<int> &hi) {
        assert(height >= 0 && !lo.empty() && lo.size()==hi.size());
        std::vector<M> f(height+1); f[0] = 1;
        for (std::size_t x = 0; x < lo.size(); ++x) {
            // Before updating, f[y] comes from the left and f[y-1] from below.
            for (int y = 0; y <= height; ++y) {
                if(y < lo[x] || y > hi[x]) f[y] = 0;
                else if(y) f[y] += f[y-1];
            }
        }
        return f.back();
    }
    // LGV gives the signed sum. To count directly require compatible endpoints.
    static M lgv(const std::vector<Point> &from, const std::vector<Point> &to,
                 const std::vector<Point> &blocked = {}) {
        assert(from.size()==to.size());
        int n = int(from.size());
        typename Trees<M>::Matrix a(n,std::vector<M>(n));
        for (int i = 0; i < n; ++i) {
            auto translate = [&](Point p) { return Point{p.first-from[i].first,p.second-from[i].second}; };
            std::vector<Point> obs; for (auto p : blocked) obs.push_back(translate(p));
            for (int j = 0; j < n; ++j) a[i][j] = avoid(translate(to[j]),obs);
        }
        return Trees<M>::det(std::move(a));
    }
};
} // namespace cp
