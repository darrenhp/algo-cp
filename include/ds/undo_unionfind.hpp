#pragma once
#include <cassert>
#include <cstddef>
#include <numeric>
#include <stack>
#include <utility>
#include <vector>

// 元素从 0 开始编号。
namespace cp {

// 可撤销并查集 · O(log n)
// 参考并致谢 hitonanode/cplib-cpp/unionfind/undo_unionfind.hpp
// 每次 unite 包括重复合并都需要对应一次 undo。空历史不可撤销。
// snapshot() 返回当前历史高度，rollback(s) 回到当前分支的旧快照。
// cp::UndoUnionFind d(3);
// d.unite(0, 1);
// d.unite(0, 1);
// d.undo();
// assert(d.same(0, 1));
// d.undo();
// assert(!d.same(0, 1));
struct UndoUnionFind {
    using pint = std::pair<int, int>;
    std::vector<int> par, cou;
    std::stack<std::pair<int, pint>> history;
    UndoUnionFind(int N) : par(N), cou(N, 1) { std::ranges::iota(par, 0); }
    int find(int x) const { return (par[x] == x) ? x : find(par[x]); }
    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (cou[x] < cou[y]) std::swap(x, y);
        history.emplace(y, pint(par[y], cou[x]));
        if (x == y) return false;
        par[y] = x;
        cou[x] += cou[y];
        return true;
    }
    std::size_t snapshot() const { return history.size(); }
    void rollback(std::size_t s) {
        assert(s <= snapshot());
        while (snapshot() > s)
            undo();
    }
    void undo() {
        assert(!history.empty());
        cou[par[history.top().first]] = history.top().second.second;
        par[history.top().first] = history.top().second.first;
        history.pop();
    }
    void reset() {
        while (!history.empty())
            undo();
    }
    int count(int x) const { return cou[find(x)]; }
    bool same(int x, int y) const { return find(x) == find(y); }
};

}
