#ifndef CP_DP_GRID_PATHS_HPP
#define CP_DP_GRID_PATHS_HPP
#include <string>
#include <vector>

// 网格路径与滚动数组 · nm
// 只能向右、向下移动，按行处理依赖。
namespace cp {
template <class T> T grid_paths(const std::vector<std::string> &grid) {
    if (grid.empty() || grid[0].empty()) return T{};
    std::vector<T> f(grid[0].size());
    f[0] = 1;
    for (const auto &row : grid)
        for (int j = 0; j < int(f.size()); ++j) {
            if (row[j] == '#')
                f[j] = T{};
            else if (j)
                f[j] += f[j - 1];
        }
    return f.back();
}
}
#endif
