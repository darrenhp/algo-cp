#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 矩形网格哈密顿路径构造 · O(hw)
// 行列从 0 开始，仅走四邻域。返回坐标序列，不重复起点，无解为空。单行或单列只能从端点出发。两维均大于 1 且面积为偶数时末点与起点相邻。
namespace cp {
inline std::vector<std::pair<int, int>> grid_hamiltonian(int h, int w, int x = 0, int y = 0) {
    using P = std::pair<int, int>;
    std::vector<P> ans;
    assert(0 <= x && x < h && 0 <= y && y < w);
    if (w == 1 || (h % 2 && w % 2 == 0 && h > 1)) {
        if (w == 1 && h == 1)
            return {{0, 0}};
        ans = grid_hamiltonian(w, h, y, x);
        for (auto &[i, j] : ans)
            std::swap(i, j);
        return ans;
    }
    if (h == 1) {
        if (y && y != w - 1)
            return {};
        for (int j = 0; j < w; ++j)
            ans.emplace_back(0, y ? w - 1 - j : j);
        return ans;
    }
    if (h % 2 == 0) {
        for (int i = 0; i < h; ++i)
            for (int j = 1; j < w; ++j)
                ans.emplace_back(i, i % 2 ? w - j : j);
        for (int i = h - 1; i >= 0; --i)
            ans.emplace_back(i, 0);
        std::ranges::rotate(ans, std::ranges::find(ans, P{x, y}));
        return ans;
    }
    if ((x + y) % 2)
        return {};
    int top = std::min(x / 2 * 2, h - 3), left = std::min(y / 2 * 2, w - 3);
    int bottom = top + 2, right = left + 2;
    // 保存有向后继，拼接时只修改边界，避免反复复制整条路径。
    std::vector<int> next(h * w, -1);
    auto id = [&](int i, int j) { return i * w + j; };
    int last = -1;
    for (int t : (x % 2 ? std::vector<int>{4, 1, 0, 3, 6, 7, 8, 5, 2}
                        : std::vector<int>{0, 1, 2, 5, 4, 3, 6, 7, 8})) {
        int u =
            id(x == bottom ? bottom - t / 3 : top + t / 3, y == right ? right - t % 3 : left + t % 3);
        if (last >= 0)
            next[last] = u;
        last = u;
    }
    // 用一条边切开 2×长度 的外圈，再接回原路径。
    auto extend = [&](int first, int len, int step, int out) {
        for (int i = 0; i + 1 < len; ++i) {
            int a = first + i * step, b = a + step;
            if (next[b] == a)
                std::swap(a, b);
            if (next[a] != b)
                continue;
            int k = (a - first) / step, d = (b - a) / step;
            auto append = [&](int u) {
                next[a] = u;
                a = u;
            };
            for (int j = k; j >= 0 && j < len; j -= d)
                append(first + j * step + out);
            for (int j = d == 1 ? 0 : len - 1; j >= 0 && j < len; j += d)
                append(first + j * step + 2 * out);
            for (int j = d == 1 ? len - 1 : 0; j != k; j -= d)
                append(first + j * step + out);
            append(b);
            return;
        }
        assert(false);
    };
    while (top > 0) {
        extend(id(top, left), right - left + 1, 1, -w);
        top -= 2;
    }
    while (bottom + 1 < h) {
        extend(id(bottom, left), right - left + 1, 1, w);
        bottom += 2;
    }
    while (left > 0) {
        extend(id(0, left), h, w, -1);
        left -= 2;
    }
    while (right + 1 < w) {
        extend(id(0, right), h, w, 1);
        right += 2;
    }
    for (int u = id(x, y); u != -1; u = next[u])
        ans.emplace_back(u / w, u % w);
    return ans;
}
} // namespace cp
