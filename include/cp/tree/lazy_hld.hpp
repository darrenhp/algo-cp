#ifndef CPG_LAZY_HLD
#define CPG_LAZY_HLD
#include "../detail/tree_ranges.hpp"
#include <optional>
namespace cp {
// Ops provides S, F, identity(), merge(a,b), apply(tag,value,length), compose(newer,older).
// Store both orientations. Tags must distribute over merge in both directions.
namespace detail {
template <class Ops> struct LazyRanges {
    using S = typename Ops::S;
    using F = typename Ops::F;
    struct Node {
        S fwd, bwd;
    };
    int h = 1;
    std::vector<Node> tree;
    std::vector<std::optional<F>> lazy;
    static S identity() { return Ops::identity(); }
    static S merge(const S &a, const S &b) { return Ops::merge(a, b); }
    static Node join(const Node &a, const Node &b) {
        return {Ops::merge(a.fwd, b.fwd), Ops::merge(b.bwd, a.bwd)};
    }
    void build(const std::vector<S> &a) {
        h = 1;
        while (h < (int)a.size()) h *= 2;
        tree.assign(2 * h, {identity(), identity()});
        lazy.assign(h, std::nullopt);
        for (int i = 0; i < (int)a.size(); ++i) tree[h + i] = {a[i], a[i]};
        for (int i = h - 1; i; --i) pull(i);
    }
    void apply(int l, int r, const F &f) {
        if (l < r) update(1, 0, h, l, r, f);
    }
    S prod(int l, int r, bool reverse) {
        if (l == r) return identity();
        Node a = query(1, 0, h, l, r);
        return reverse ? a.bwd : a.fwd;
    }
    void set(int i, const S &x) {
        for (int k = h / 2; k; k /= 2) push((h + i) / (2 * k), 2 * k);
        tree[h + i] = {x, x};
        for (int j = (h + i) / 2; j; j /= 2) pull(j);
    }

  private:
    void pull(int i) { tree[i] = join(tree[2 * i], tree[2 * i + 1]); }
    void push(int i, int len) {
        if (!lazy[i]) return;
        tag(2 * i, len / 2, *lazy[i]);
        tag(2 * i + 1, len / 2, *lazy[i]);
        lazy[i].reset();
    }
    void tag(int i, int len, const F &f) {
        tree[i].fwd = Ops::apply(f, tree[i].fwd, len);
        tree[i].bwd = Ops::apply(f, tree[i].bwd, len);
        if (i < h) lazy[i] = lazy[i] ? Ops::compose(f, *lazy[i]) : f;
    }
    void update(int i, int l, int r, int a, int b, const F &f) {
        if (a <= l && r <= b) return tag(i, r - l, f);
        push(i, r - l);
        int m = (l + r) / 2;
        if (a < m) update(i * 2, l, m, a, b, f);
        if (m < b) update(i * 2 + 1, m, r, a, b, f);
        pull(i);
    }
    Node query(int i, int l, int r, int a, int b) {
        if (a <= l && r <= b) return tree[i];
        push(i, r - l);
        int m = (l + r) / 2;
        if (b <= m) return query(i * 2, l, m, a, b);
        if (a >= m) return query(i * 2 + 1, m, r, a, b);
        return join(query(i * 2, l, m, a, b), query(i * 2 + 1, m, r, a, b));
    }
};
} // namespace detail
template <class Ops> using LazyHLD = TreeRanges<detail::LazyRanges<Ops>>;
struct RangeAddSum {
    using S = long long;
    using F = long long;
    static S identity() { return 0; }
    static S merge(S a, S b) { return a + b; }
    static S apply(F f, S a, int len) { return a + f * len; }
    static F compose(F newer, F older) { return newer + older; }
};
} // namespace cp
#endif
