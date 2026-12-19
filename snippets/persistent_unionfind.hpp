#pragma once
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 全可持久化并查集。版本 0 为空图，unite 从任意版本派生新版本。
// 按大小合并，不压缩路径。查询与更新 O(log² n)，成功合并新增 O(log n) 节点。
// cp::PersistentUnionFind d(4);
// int a=d.unite(0,0,1);
// int b=d.unite(a,1,2), c=d.unite(a,1,3);
// assert(d.same(b,0,2) && !d.same(c,0,2));
// assert(d.count(a,0)==2 && d.groups(c)==2);
struct PersistentUnionFind {
  private:
    // 内部节点存左右儿子，叶子的 l 存父亲或负大小。0 表示整段均为单点。
    struct Node {
        int l, r;
    };
    int n;
    std::vector<Node> tree{{0, 0}};
    std::vector<int> roots{0}, components;
    int get(int p, int x) const {
        int l = 0, r = n;
        while (p && r - l > 1) {
            int m = l + (r - l) / 2;
            if (x < m)
                p = tree[p].l, r = m;
            else
                p = tree[p].r, l = m;
        }
        return p ? tree[p].l : -1;
    }
    int set(int p, int l, int r, int x, int v) {
        int q = tree.size();
        tree.push_back(tree[p]);
        if (r - l == 1)
            tree[q].l = v;
        else {
            int m = l + (r - l) / 2;
            if (x < m)
                tree[q].l = set(tree[p].l, l, m, x, v);
            else
                tree[q].r = set(tree[p].r, m, r, x, v);
        }
        return q;
    }
    std::pair<int, int> leader(int version, int x) const {
        assert(0 <= x && x < n);
        int p = roots.at(version);
        while (true) {
            int v = get(p, x);
            if (v < 0) return {x, -v};
            x = v;
        }
    }

  public:
    explicit PersistentUnionFind(int n) : n(n), components{n} { assert(n >= 0); }
    int find(int version, int x) const { return leader(version, x).first; }
    int count(int version, int x) const { return leader(version, x).second; }
    int groups(int version) const { return components.at(version); }
    bool same(int version, int x, int y) const { return find(version, x) == find(version, y); }
    int unite(int version, int x, int y) {
        auto [a, s] = leader(version, x);
        auto [b, t] = leader(version, y);
        int p = roots[version];
        if (a != b) {
            if (s < t) std::swap(a, b);
            p = set(p, 0, n, a, -s - t);
            p = set(p, 0, n, b, a);
        }
        roots.push_back(p);
        components.push_back(components[version] - (a != b));
        return int(roots.size()) - 1;
    }
};

} // namespace cp
