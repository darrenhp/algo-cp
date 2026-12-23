#pragma once
#include <vector>
#include <utility>
#include <cassert>

// 无标号树枚举 · 按重心拼接有序的分支多重集，双重心时两半无序。
// 顶点从 0 开始，回调接收边表。n=0 不输出，n=1 输出空边表。树形数量增长很快，限小规模。
namespace cp {
template <class Emit> void unlabeled_trees(int n, Emit emit, bool asymmetric = false) {
    assert(n >= 0);
    if (!n)
        return;
    using Edges = std::vector<std::pair<int, int>>;
    struct Tree {
        int size;
        Edges edges;
    };
    std::vector<Tree> pool;
    auto attach = [](Edges &v, int start, const Tree &t) {
        v.emplace_back(0, start);
        for (auto [x, y] : t.edges)
            v.emplace_back(x + start, y + start);
    };
    auto list = [&](int size, int end, auto &&visit) {
        Edges e;
        auto rec = [&](auto &&self, int first, int used) -> void {
            if (used == size) {
                visit(e);
                return;
            }
            for (int i = first; i < end && pool[i].size <= size - used; ++i) {
                int old = e.size();
                attach(e, used, pool[i]);
                self(self, i + int(asymmetric), used + pool[i].size);
                e.resize(old);
            }
        };
        rec(rec, 0, 1);
    };
    int half = 0;
    for (int s = 1; s <= n / 2; ++s) {
        half = pool.size();
        list(s, half, [&](auto &e) { pool.push_back({s, e}); });
    }
    list(n, n % 2 ? int(pool.size()) : half, emit);
    if (n % 2 == 0)
        for (int i = half; i < int(pool.size()); ++i)
            for (int j = half; j < i + int(!asymmetric); ++j) {
                auto e = pool[i].edges;
                attach(e, n / 2, pool[j]);
                emit(e);
            }
}
// 非对称树禁止相同分支，双重心的两半也不得同构。
template <class Emit> void asymmetric_trees(int n, Emit emit) {
    unlabeled_trees(n, std::move(emit), true);
}
} // namespace cp
