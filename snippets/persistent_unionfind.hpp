#pragma once
#include "persistent_array.hpp"
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 全可持久化并查集。版本 0 为空图，unite 从任意版本派生新版本。
// 按大小合并，不压缩路径。查询与更新 O(log² n)，成功合并新增 O(log n) 节点。
// cp::PersistentUnionFind d(4);
// int a = d.unite(0, 0, 1);
// int b = d.unite(a, 1, 2), c = d.unite(a, 1, 3);
// assert(d.same(b, 0, 2) && !d.same(c, 0, 2));
// assert(d.count(a, 0) == 2 && d.groups(c) == 2);
struct PersistentUnionFind {
  private:
    PersistentArray<int> parent;
    std::vector<int> components;
    std::pair<int, int> leader(int v, int x) const {
        while (true) {
            int p = parent.get(v, x);
            if (p < 0) return {x, -p};
            x = p;
        }
    }

  public:
    explicit PersistentUnionFind(int n) : parent(n, -1), components{n} {}
    int versions() const { return parent.versions(); }
    int node_count() const { return parent.node_count(); }
    int find(int version, int x) const { return leader(version, x).first; }
    int count(int version, int x) const { return leader(version, x).second; }
    int groups(int version) const { return components.at(version); }
    bool same(int version, int x, int y) const { return find(version, x) == find(version, y); }
    int unite(int version, int x, int y) {
        auto [a, s] = leader(version, x);
        auto [b, t] = leader(version, y);
        if (s < t) std::swap(a, b);
        int next = a == b ? parent.fork(version) : parent.set_pair(version, a, -s - t, b, a);
        components.push_back(components[version] - (a != b));
        return next;
    }
};
} // namespace cp
