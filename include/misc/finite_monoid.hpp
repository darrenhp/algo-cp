#pragma once
#include <vector>
#include <utility>
#include <algorithm>
#include <stdexcept>
#include <cassert>

// 有限幺半群的生成元关系表 · 取决于合并前生成的临时状态数
// 生成元从 0 到 k−1，空词为单位元。表的第 0 行对应单位元。仅适合有限表示的小问题。临时状态达到 limit 而仍需扩展时抛出 length_error，不能据此判定无限。
namespace cp {
inline std::vector<std::vector<int>>
finite_monoid(int k, const std::vector<std::pair<std::vector<int>, std::vector<int>>> &rules,
              int limit = 100000) {
    assert(k >= 0);
    std::vector<int> p;
    std::vector<std::vector<int>> t;
    auto create = [&]() {
        int i = p.size();
        if (i >= limit)
            throw std::length_error("finite_monoid");
        p.push_back(i);
        t.emplace_back(k, -1);
        return i;
    };
    auto root = [&](int i) {
        while (p[i] != i) {
            p[i] = p[p[i]];
            i = p[i];
        }
        return i;
    };
    auto step = [&](int u, int a) {
        u = root(u);
        int v = t[u].at(a);
        if (v < 0) {
            v = create();
            t[u][a] = v;
        }
        return root(v);
    };
    auto walk = [&](int u, const auto &word) {
        for (int a : word)
            u = step(u, a);
        return u;
    };
    create();
    for (int i = 0; i < int(t.size()); ++i)
        if (root(i) == i) {
            for (auto &[a, b] : rules) {
                int x = walk(i, a), y = walk(i, b);
                std::vector<std::pair<int, int>> st{{x, y}};
                while (!st.empty()) {
                    auto [u, v] = st.back();
                    st.pop_back();
                    u = root(u);
                    v = root(v);
                    if (u == v)
                        continue;
                    if (u > v)
                        std::swap(u, v);
                    p[v] = u;
                    for (int j = 0; j < k; ++j)
                        if (t[v][j] >= 0) {
                            if (t[u][j] < 0)
                                t[u][j] = t[v][j];
                            else
                                st.emplace_back(t[u][j], t[v][j]);
                        }
                }
            }
            for (int a = 0; a < k; ++a)
                step(i, a);
        }
    std::vector<int> id(t.size());
    std::vector<std::vector<int>> ans;
    for (int i = 0; i < int(t.size()); ++i)
        if (root(i) == i) {
            id[i] = ans.size();
            ans.push_back(t[i]);
        }
    for (auto &row : ans)
        for (int &v : row)
            v = id[root(v)];
    return ans;
}
} // namespace cp
