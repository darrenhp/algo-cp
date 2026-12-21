#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 元素从 0 开始编号。
namespace cp {

// 部分可持久化并查集。仅向最新版本加边，每次调用都推进时刻，包括冗余边。
// 历史查询、合并与首次连通 O(log n)，总空间 O(n)。
// cp::PartialUnionFind d(4);
// d.unite(0, 1);
// d.unite(1, 0);
// d.unite(1, 2);
// assert(d.count(2, 0) == 2 && d.first_same(0, 2) == 3);
// assert(!d.same(1, 0, 2) && d.first_same(2, 3) == -1);
struct PartialUnionFind {
  private:
    int now = 0;
    std::vector<int> parent, since;
    std::vector<std::vector<std::pair<int, int>>> history;

  public:
    explicit PartialUnionFind(int n) : parent(n, -1), since(n), history(n) {}
    void reset(int n) { *this = PartialUnionFind(n); }
    // t ∈ [0,time()] 表示前 t 次 unite，初始时刻为 0。
    int time() const { return now; }
    int find(int t, int x) const {
        assert(0 <= t && t <= now && 0 <= x && x < int(parent.size()));
        while (parent[x] >= 0 && since[x] <= t)
            x = parent[x];
        return x;
    }
    bool same(int t, int x, int y) const { return find(t, x) == find(t, y); }
    int count(int t, int x) const {
        const auto &h = history[find(t, x)];
        auto it = std::upper_bound(h.begin(), h.end(), t,
                                   [](int t, const auto &p) { return t < p.first; });
        return it == h.begin() ? 1 : (it - 1)->second;
    }
    // 返回是否合并了不同集合，新时刻用 time() 读取。
    bool unite(int x, int y) {
        x = find(now, x);
        y = find(now, y);
        ++now;
        if (x == y) return false;
        if (parent[x] > parent[y]) std::swap(x, y);
        parent[x] += parent[y];
        parent[y] = x;
        since[y] = now;
        history[x].emplace_back(now, -parent[x]);
        return true;
    }
    // 自身返回 0，至今不连通返回 -1。
    int first_same(int x, int y) const {
        if (!same(now, x, y)) return -1;
        // 向根走时挂接时间严格递增。优先跨过时间较小的边，直到相遇。
        int t = 0;
        while (x != y) {
            if (parent[x] < 0 || (parent[y] >= 0 && since[x] > since[y])) std::swap(x, y);
            t = since[x];
            x = parent[x];
        }
        return t;
    }
};

}
