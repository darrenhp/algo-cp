

#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 可持久化数组 · O(log n) · CP DS
// 版本 0 用同一个值初始化 n 项。set(v,i,x) 返回新版本号，get(v,i) 不建点。
// cp::PersistentArray<int> a(8, -1);
// int x = a.set(0, 3, 7);
// int y = a.set(0, 3, 2);
// assert(a.get(x, 3) == 7 && a.get(y, 3) == 2 && a.get(0, 3) == -1);
template <class T> class PersistentArray {
    // 内部节点只存两个下标。到达叶子后，下标指向独立的值池。
    struct Node {
        int l, r;
    };
    std::vector<Node> nodes{{0, 0}};
    std::vector<T> values;
    std::vector<int> roots{0};
    int n;
    struct Write {
        int pos;
        const T &value;
    };
    // a.pos <= b.pos。同一路径只复制一次，同位置以后写入的 b 为准。
    int put(int p, int l, int r, Write a, Write b) {
        if (r - l == 1) {
            values.push_back(b.value);
            return int(values.size()) - 1;
        }
        Node u = nodes[p];
        int m = l + (r - l) / 2;
        if (a.pos < m) u.l = put(u.l, l, m, a, b.pos < m ? b : a);
        if (b.pos >= m) u.r = put(u.r, m, r, a.pos >= m ? a : b, b);
        nodes.push_back(u);
        return int(nodes.size()) - 1;
    }
    int save(int p) {
        roots.push_back(p);
        return versions() - 1;
    }

  public:
    PersistentArray(int n, T initial) : values{initial}, n(n) { assert(n >= 0); }
    int versions() const { return int(roots.size()); }
    int node_count() const { return int(nodes.size() + values.size() - 2); }
    int fork(int v) { return save(roots.at(v)); }
    int set(int v, int i, const T &x) { return set_pair(v, i, x, i, x); }
    int set_pair(int v, int i, const T &x, int j, const T &y) {
        assert(0 <= i && i < n && 0 <= j && j < n);
        int p = roots.at(v);
        return save(i <= j ? put(p, 0, n, {i, x}, {j, y}) : put(p, 0, n, {j, y}, {i, x}));
    }
    T get(int v, int i) const {
        assert(0 <= i && i < n);
        int p = roots.at(v), l = 0, r = n;
        while (p && r - l > 1) {
            int m = l + (r - l) / 2;
            if (i < m) {
                p = nodes[p].l;
                r = m;
            } else {
                p = nodes[p].r;
                l = m;
            }
        }
        return values[p];
    }
};
} // namespace cp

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
