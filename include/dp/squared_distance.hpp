#ifndef CP_DP_SQUARED_DISTANCE_HPP
#define CP_DP_SQUARED_DISTANCE_HPP
#include <vector>

// 平方距离变换与分层最短路 · k(n+m) log n
// 普通道路可走任意次，最多 k 次飞行，飞行代价是编号差的平方。
namespace cp {
inline std::vector<long long> squared_distance(const std::vector<long long> &f) {
    using Wide = __int128;
    struct Arc { int site; Wide start; };
    std::vector<Arc> hull;
    int n = f.size();
    for (int j = 0; j < n; ++j) {
        Wide start = 0;
        while (!hull.empty()) {
            int k = hull.back().site;
            Wide a = Wide(f[j]) - f[k] + Wide(j)*j - Wide(k)*k;
            Wide b = 2 * Wide(j-k);
            start = a / b + (a % b > 0);
            if (start > hull.back().start) break;
            hull.pop_back();
        }
        hull.push_back({j, hull.empty() ? 0 : start});
    }
    std::vector<long long> g(n);
    for (int i = 0, p = 0; i < n; ++i) {
        while (p+1 < int(hull.size()) && hull[p+1].start <= i) ++p;
        int j = hull[p].site;
        g[i] = f[j] + 1LL*(i-j)*(i-j);
    }
    return g;
}
}
#endif
