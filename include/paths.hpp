#pragma once
#include "modint.hpp"
#include <utility>

namespace comb {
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
};
} // namespace comb
