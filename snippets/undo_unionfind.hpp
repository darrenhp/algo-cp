#pragma once
#include <cassert>
#include <cstddef>
#include <numeric>
#include <stack>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 可撤销并查集 · O(log n) · hitonanode/cplib-cpp/unionfind/undo_unionfind.hpp
// 每次 unite 包括重复合并都需要对应一次 undo。空历史不可撤销。
// snapshot() 返回当前历史高度，rollback(s) 回到当前分支的旧快照。
// cp::UndoUnionFind d(3);
// d.unite(0, 1);
// d.unite(0, 1);
// d.undo();
// assert(d.same(0, 1));
// d.undo();
// assert(!d.same(0, 1));
// UnionFind, able to rewind to the previous state by undo()
// Written for Educational Codeforces 62 F, although not verified yet.
struct UndoUnionFind {
    using pint = std::pair<int, int>;
    std::vector<int> par, cou;
    std::stack<std::pair<int, pint>> history;
    UndoUnionFind(int N) : par(N), cou(N, 1) { std::iota(par.begin(), par.end(), 0); }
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
/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

} // namespace cp
