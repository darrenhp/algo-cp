#pragma once
#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>
#include "monoid.hpp"

// 可回滚并查集与连通块聚合 · 合并 O(log n)，撤销一步 O(1)
// 每次合并保存两个根的父指针和新根原有的聚合值，按大小合并。
// 要求交换幺半群。顶点从 0 开始，每次 unite 或 apply 都记一条历史。
namespace cp {
// 顶点从 0 开始。M 为交换幺半群。按大小合并，不压缩路径。
// 参考并致谢 hitonanode/cplib-cpp/unionfind/undo_unionfind.hpp
namespace detail {
struct NoAggregate {
    struct S {};
};
} // namespace detail
template <class M> class UndoMonoidUnionFind {
    static constexpr bool aggregate = !std::is_same_v<M, detail::NoAggregate>;
    using S = typename M::S;
    struct Change {
        int x, y, px, py;
        [[no_unique_address]] S old;
    };
    std::vector<int> p;
    std::vector<S> val;
    std::vector<Change> history;
    void save(int x, int y) {
        if constexpr (aggregate)
            history.push_back({x, y, p[x], p[y], val[x]});
        else
            history.push_back({x, y, p[x], p[y], {}});
    }

  public:
    explicit UndoMonoidUnionFind(int n)
        requires(!aggregate)
        : p(n, -1) {}
    explicit UndoMonoidUnionFind(std::vector<S> a)
        requires aggregate
        : p(a.size(), -1), val(std::move(a)) {}
    int leader(int x) const {
        while (p.at(x) >= 0)
            x = p[x];
        return x;
    }
    int size(int x) const { return -p[leader(x)]; }
    bool same(int x, int y) const { return leader(x) == leader(y); }
    int find(int x) const { return leader(x); }
    int count(int x) const { return size(x); }
    void reset() { rollback(0); }
    S prod(int x) const
        requires aggregate
    {
        return val[leader(x)];
    }
    int snapshot() const { return history.size(); }
    // 每次合并或追加都对应一次 undo，包括已连通的合并。
    bool unite(int x, int y) {
        x = leader(x);
        y = leader(y);
        if (p[x] > p[y])
            std::swap(x, y);
        save(x, y);
        if (x == y)
            return false;
        if constexpr (aggregate)
            val[x] = M::op(val[x], val[y]);
        p[x] += p[y];
        p[y] = x;
        return true;
    }
    // 将 v 合并到 x 所在连通块的聚合值中，记录一次操作。
    void apply(int x, S v)
        requires aggregate
    {
        x = leader(x);
        save(x, x);
        val[x] = M::op(val[x], v);
    }
    void undo() {
        assert(!history.empty());
        auto [x, y, a, b, v] = history.back();
        history.pop_back();
        p[x] = a;
        p[y] = b;
        if constexpr (aggregate)
            val[x] = v;
    }
    // 回退到当前历史中的快照 t，保留前 t 次操作。
    void rollback(int t) {
        assert(0 <= t && t <= snapshot());
        while (snapshot() > t)
            undo();
    }
};
using UndoUnionFind = UndoMonoidUnionFind<detail::NoAggregate>;
} // namespace cp
