#pragma once
#include <cassert>
#include <utility>
#include <vector>

namespace cp {

// 带权并查集 · 合并与查询均摊 O(α(n))，T 需支持加减与相等比较。
// cp::WeightedDSU<long long> d(3);
// d.merge(0, 1, 4);
// d.merge(1, 2, -2);
// assert(d.diff(0, 2).second == 2 && !d.merge(0, 2, 3));
template <class T> class WeightedDSU {
    std::vector<int> parent;
    std::vector<T> delta; // 势能减去父亲的势能
  public:
    explicit WeightedDSU(int n) : parent(n, -1), delta(n) {}
    void reset(int n) { *this = WeightedDSU(n); }
    bool same(int x, int y) { return find(x) == find(y); }
    int count(int x) { return -parent[find(x)]; }
    // 返回 x 相对于所在集合根的势差。
    T weight(int x) {
        find(x);
        return delta[x];
    }
    int find(int x) {
        assert(0 <= x && x < int(parent.size()));
        if (parent[x] < 0) return x;
        int p = parent[x], r = find(p);
        delta[x] = delta[x] + delta[p];
        return parent[x] = r;
    }
    // 点从 0 开始，返回 {是否连通, 势能[y] - 势能[x]}。
    std::pair<bool, T> diff(int x, int y) {
        int a = find(x), b = find(y);
        if (a != b) return {false, T{}};
        return {true, delta[y] - delta[x]};
    }
    // 加入 value[y]-value[x]=w。重复且相容返回 true，冲突返回 false。
    bool merge(int x, int y, T w) {
        int a = find(x), b = find(y);
        if (a == b) return delta[y] - delta[x] == w;
        T gap = w + delta[x] - delta[y];
        if (parent[a] <= parent[b]) {
            parent[a] += parent[b];
            parent[b] = a;
            delta[b] = gap;
        } else {
            parent[b] += parent[a];
            parent[a] = b;
            delta[a] = T{} - gap;
        }
        return true;
    }
};

}
