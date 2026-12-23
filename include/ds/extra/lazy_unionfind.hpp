#pragma once
#include <vector>
#include <utility>
// 整块作用与单点赋值并查集 · 单次 O(log n)
// 下标 0 基。A 提供交换群 S 的 op、neg，可逆作用 F 的 id、inv、compose(f,g) 即先 g 后 f，以及 mapping(f,sum,size)。作用须与聚合相容。
namespace cp {
template <class A> class LazyUnionFind {
    using S = typename A::S;
    using F = typename A::F;
    std::vector<int> p;
    std::vector<S> base, total;
    std::vector<F> tag;
    F action(int i) const {
        F f = tag[i];
        while (p[i] >= 0) {
            i = p[i];
            f = A::compose(tag[i], f);
        }
        return f;
    }

  public:
    explicit LazyUnionFind(const std::vector<S> &a)
        : p(a.size(), -1), base(a), total(a), tag(a.size(), A::id()) {}
    int find(int i) const {
        while (p[i] >= 0)
            i = p[i];
        return i;
    }
    int count(int i) const { return -p[find(i)]; }
    bool same(int i, int j) const { return find(i) == find(j); }
    S get(int i) const { return A::mapping(action(i), base[i], 1); }
    S sum(int i) const { return total[find(i)]; }
    void apply(int i, F f) {
        i = find(i);
        tag[i] = A::compose(f, tag[i]);
        total[i] = A::mapping(f, total[i], -p[i]);
    }
    void set(int i, S x) {
        int r = find(i);
        auto f = action(i);
        total[r] = A::op(A::op(total[r], A::neg(A::mapping(f, base[i], 1))), x);
        base[i] = A::mapping(A::inv(f), x, 1);
    }
    bool unite(int i, int j) {
        i = find(i);
        j = find(j);
        if (i == j)
            return false;
        if (p[i] > p[j])
            std::swap(i, j);
        tag[j] = A::compose(A::inv(tag[i]), tag[j]);
        total[i] = A::op(total[i], total[j]);
        p[i] += p[j];
        p[j] = i;
        return true;
    }
};
} // namespace cp
