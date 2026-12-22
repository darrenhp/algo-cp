#pragma once
#include <algorithm>
#include <array>
#include <map>
#include <utility>
#include <vector>

// 滑块拼图构造与空格路径 · N 格最坏 O(N⁴ log N) 时间，O(N³) 工作空间
// 坐标从 0 开始。恰有一个 −1 为空格。含起点，无解返回空，不保证最短。适合中小棋盘。单行单列时非空元素相对次序不变。
namespace cp {
inline std::vector<std::pair<int, int>> sliding_puzzle(const std::vector<std::vector<int>> &from,
                                                       const std::vector<std::vector<int>> &to) {
    using Path = std::vector<std::pair<int, int>>;
    int h = from.size();
    if (!h || int(to.size()) != h)
        return {};
    int w = from[0].size(), n = h * w;
    std::vector<int> a, b;
    for (int i = 0; i < h; ++i) {
        if (int(from[i].size()) != w || int(to[i].size()) != w)
            return {};
        a.insert(a.end(), from[i].begin(), from[i].end());
        b.insert(b.end(), to[i].begin(), to[i].end());
    }
    if (std::ranges::count(a, -1) != 1 || std::ranges::count(b, -1) != 1)
        return {};
    auto pos = [&](int x) { return std::pair{x / w, x % w}; };
    int start = std::ranges::find(a, -1) - a.begin(), target = std::ranges::find(b, -1) - b.begin();
    if (h == 1 || w == 1) {
        Path ans{pos(start)};
        while (start != target) {
            int j = start + (start < target ? 1 : -1);
            std::swap(a[start], a[j]);
            start = j;
            ans.push_back(pos(start));
        }
        return a == b ? ans : Path{};
    }
    Path tail;
    while (target != n - 1) {
        tail.push_back(pos(target));
        int v = target + (target % w == w - 1 ? w : 1);
        std::swap(b[target], b[v]);
        target = v;
    }
    std::map<int, std::vector<int>> where;
    for (int i = 0; i < n; ++i)
        where[b[i]].push_back(i);
    int u = -1, v = -1;
    std::vector<int> label(n);
    for (int i = 0; i < n; ++i) {
        auto &r = where[a[i]];
        if (r.empty())
            return {};
        if (r.size() > 1) {
            u = r.back();
            v = r[r.size() - 2];
        }
        label[i] = r.back();
        r.pop_back();
    }
    // 用目标格编号区分同值牌。每步既切换空格颜色，也切换排列奇偶性。
    int parity = (start / w + start % w + h + w) % 2;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < i; ++j)
            parity ^= label[j] > label[i];
    if (parity) {
        if (u < 0)
            return {};
        std::iter_swap(std::ranges::find(label, u), std::ranges::find(label, v));
    }
    int blank = start;
    Path out{pos(blank)};
    std::vector<bool> fixed(n);
    auto place = [&](int x, int y = -1, bool last = false) {
        using State = std::array<int, 3>;
        auto find = [&](int k) { return k < 0 ? -1 : int(std::ranges::find(label, k) - label.begin()); };
        State init{blank, find(x), find(y)};
        std::vector<State> q{init};
        std::map<State, int> prev{{init, -1}};
        for (int i = 0; i < int(q.size()); ++i) {
            auto [z, r, s] = q[i];
            if (r == x && s == y && (!last || z == n - 1)) {
                std::vector<int> moves;
                for (int j = i; j > 0; j = prev.at(q[j]))
                    moves.push_back(q[j][0]);
                for (auto it = moves.rbegin(); it != moves.rend(); ++it) {
                    std::swap(label[*it], label[blank]);
                    blank = *it;
                    out.push_back(pos(blank));
                }
                fixed[x] = true;
                if (y >= 0)
                    fixed[y] = true;
                return true;
            }
            for (int d : {-w, w, -1, 1}) {
                int j = z + d;
                if (j < 0 || j >= n || fixed[j] || ((d == 1 || d == -1) && j / w != z / w))
                    continue;
                State t{j, r == j ? z : r, s == j ? z : s};
                if (prev.emplace(t, i).second)
                    q.push_back(t);
            }
        }
        return false;
    };
    for (int i = 0; i < h - 2; ++i) {
        for (int j = 0; j < w - 2; ++j)
            if (!place(i * w + j))
                return {};
        if (!place(i * w + w - 2, i * w + w - 1))
            return {};
    }
    for (int j = 0; j < w - 2; ++j)
        if (!place(n - 2 * w + j, n - w + j))
            return {};
    if (!place(n - w - 2, n - w - 1, true))
        return {};
    out.insert(out.end(), tail.rbegin(), tail.rend());
    return out;
}
} // namespace cp
