#pragma once
#include <array>
#include <cassert>
#include <utility>
#include <vector>
// 枚举凸多边形三角剖分 · 每个剖分 O(n)
// 顶点按环序从 0 编号，n≥3。回调接收 n−2 个三角形，返回 false 提前终止。
namespace geo {
template <class Emit> void triangulations(int n, Emit emit) {
    assert(n >= 3);
    std::vector<std::array<int, 3>> tri;
    std::vector<std::pair<int, int>> todo{{0, n - 1}};
    auto dfs = [&](auto &&self) -> bool {
        if (todo.empty())
            return emit(std::as_const(tri));
        auto [l, r] = todo.back();
        todo.pop_back();
        for (int i = l + 1; i < r; i++) {
            auto old = todo.size();
            tri.push_back({l, i, r});
            if (i > l + 1)
                todo.emplace_back(l, i);
            if (r > i + 1)
                todo.emplace_back(i, r);
            if (!self(self))
                return false;
            todo.resize(old);
            tri.pop_back();
        }
        todo.emplace_back(l, r);
        return true;
    };
    dfs(dfs);
}
} // namespace geo
