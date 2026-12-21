#pragma once
#include <cassert>
#include <optional>
#include <vector>

// CUT begin
namespace cp {

// 带权并查集 · 合并与查询均摊 O(α(n))，T 需支持加减与相等比较。
// cp::WeightedDSU<long long> d(3);
// d.merge(0, 1, 4);
// d.merge(1, 2, -2);
// assert(d.diff(0, 2) == 2 && !d.merge(0, 2, 3));
template <class T> class WeightedDSU {
    std::vector<int> parent;
    std::vector<T> delta; // 势能减去父亲的势能
  public:
    explicit WeightedDSU(int n) : parent(n, -1), delta(n) {}
    int find(int x) {
        assert(0 <= x && x < int(parent.size()));
        if (parent[x] < 0) return x;
        int p = parent[x], r = find(p);
        delta[x] = delta[x] + delta[p];
        return parent[x] = r;
    }
    std::optional<T> diff(int x, int y) {
        int a = find(x), b = find(y);
        if (a != b) return std::nullopt;
        return delta[y] - delta[x];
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

} // namespace cp
