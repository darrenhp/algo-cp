#pragma once
#include <cassert>
#include <deque>
#include <vector>

// CUT begin
namespace cp {

// 可持久化仿射变换与同下标区间复制，O(log n) 时间与新增空间。版本 0 为初始数组。
// cp::PersistentAffine<> t({1,2,3});
// int a=t.apply(0,0,3,2,1);
// int b=t.copy(a,0,1,3);
// assert(t.sum(b,0,3)==8 && t.sum(a,0,3)==15);
template <int MOD = 998244353> class PersistentAffine {
    static_assert(MOD > 1);
    using I = long long;
    struct Tag {
        int a = 1, b = 0;
    };
    struct Node {
        int left, right, sum;
        Tag lazy;
    };
    // 视图携带来自祖先的变换。下探时不改写共享节点。
    struct View {
        int p;
        Tag after;
    };
    std::deque<Node> pool;
    std::vector<int> roots;
    int n;
    static int norm(I x) {
        x %= MOD;
        return int(x < 0 ? x + MOD : x);
    }
    static Tag compose(Tag f, Tag g) { return {norm(I(f.a) * g.a), norm(I(f.a) * g.b + f.b)}; }
    static int eval(Tag f, int sum, int len) { return norm(I(f.a) * sum + I(f.b) * len); }
    int save(Node v) {
        pool.push_back(v);
        return int(pool.size()) - 1;
    }
    int join(int a, int b) { return save({a, b, norm(I(pool[a].sum) + pool[b].sum), {}}); }
    int build(const std::vector<int> &v, int l, int r) {
        if (r - l == 1) return save({-1, -1, norm(v[l]), {}});
        int m = (l + r) / 2;
        int a = build(v, l, m), b = build(v, m, r);
        return join(a, b);
    }
    View child(View v, bool right) const {
        const auto &u = pool[v.p];
        return {right ? u.right : u.left, compose(v.after, u.lazy)};
    }
    int materialize(View v, int len) {
        if (v.after.a == 1 && v.after.b == 0) return v.p;
        Node u = pool[v.p];
        u.sum = eval(v.after, u.sum, len);
        u.lazy = compose(v.after, u.lazy);
        return save(u);
    }
    // 区间内取 src，区间外取 dst。更新等价于从带额外变换的自身复制。
    int splice(View dst, View src, int l, int r, int x, int y) {
        if (y <= l || r <= x) return materialize(dst, r - l);
        if (x <= l && r <= y) return materialize(src, r - l);
        int m = (l + r) / 2;
        int a = splice(child(dst, false), child(src, false), l, m, x, y);
        int b = splice(child(dst, true), child(src, true), m, r, x, y);
        return join(a, b);
    }
    int read(View v, int l, int r, int x, int y) const {
        if (y <= l || r <= x) return 0;
        if (x <= l && r <= y) return eval(v.after, pool[v.p].sum, r - l);
        int m = (l + r) / 2;
        return norm(I(read(child(v, false), l, m, x, y)) + read(child(v, true), m, r, x, y));
    }
    int edit(int dst, View src, int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        int p = roots.at(dst);
        roots.push_back(l == r ? p : splice({p, {}}, src, 0, n, l, r));
        return int(roots.size()) - 1;
    }

  public:
    explicit PersistentAffine(const std::vector<int> &v) : n(v.size()) {
        roots.push_back(n ? build(v, 0, n) : -1);
    }
    int apply(int v, int l, int r, I a, I b) {
        return edit(v, {roots.at(v), {norm(a), norm(b)}}, l, r);
    }
    int copy(int dst, int src, int l, int r) { return edit(dst, {roots.at(src), {}}, l, r); }
    int sum(int v, int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return read({roots.at(v), {}}, 0, n, l, r);
    }
};

} // namespace cp
