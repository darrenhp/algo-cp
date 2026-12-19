#pragma once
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
