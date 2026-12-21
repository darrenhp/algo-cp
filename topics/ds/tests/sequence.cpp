#include "tests/seed.hpp"
#include "ds/actions.hpp"
#include "ds/dynamic_lazy_segtree.hpp"
#include "ds/dynamic_segtree_2d.hpp"
#include "ds/dynamic_wavelet_matrix.hpp"
#include "ds/lazy_segtree.hpp"
#include "ds/monoid.hpp"
#include "ds/sqrt_tree.hpp"
#include "ds/weight_balanced_tree.hpp"
#include <climits>
#include <map>
#include <random>

std::mt19937 rng(test_seed(873100));
int pick(int n) {
    return rng() % n;
}
using M = cp::AffineMonoid<>;
using F = M::S;
F random_f() {
    return {pick(12), pick(30)};
}
void static_tree(int n) {
    std::vector<F> a(n);
    for (auto &x : a)
        x = random_f();
    cp::SqrtTree<M> t(a);
    for (int i = 0; i < 120; i++) {
        int l = pick(n + 1), r = pick(n + 1);
        if (l > r) std::swap(l, r);
        int val = 7;
        for (int j = l; j < r; j++)
            val = a[j](val);
        assert(t.prod(l, r)(7) == val);
    }
}
void versions() {
    cp::WeightBalancedTree<M> t;
    std::vector<int> roots{0};
    std::vector<std::vector<F>> versions(1);
    for (int i = 1; i < 5000; i++) {
        int j = pick(4) ? i - 1 : pick(i);
        auto a = versions[j];
        int p = roots[j], n = a.size();
        int k = pick(n + 1), op = pick(6);
        if (!n || op < 2) {
            auto f = random_f();
            p = t.insert(p, k, f);
            a.insert(a.begin() + k, f);
        } else if (op == 2) {
            k = pick(n);
            p = t.erase(p, k);
            a.erase(a.begin() + k);
        } else if (op == 3) {
            k = pick(n);
            a[k] = random_f();
            p = t.set(p, k, a[k]);
        } else if (op == 4 && n < 256) {
            int v = pick(i);
            if (versions[v].size() < 256) {
                p = t.concat(p, roots[v]);
                a.insert(a.end(), versions[v].begin(), versions[v].end());
            }
        } else {
            auto [x, y] = t.split(p, k);
            p = t.concat(y, x);
            std::rotate(a.begin(), a.begin() + k, a.end());
        }
        roots.push_back(p);
        versions.push_back(a);
        assert(t.size(p) == int(a.size()));
        int l = pick(a.size() + 1), r = pick(a.size() + 1);
        if (l > r) std::swap(l, r);
        auto f = M::e();
        for (int z = l; z < r; z++)
            f = M::op(f, a[z]);
        assert(t.prod(p, l, r) == f);
        if (n) assert(t.get(roots[j], 0) == versions[j][0]);
    }
    int p = t.build({random_f()});
    for (int i = 0; i < 15; i++)
        p = t.concat(p, p);
    for (int i = 0; i < 5000; i++) {
        auto [x, y] = t.split(p, pick(t.size(p) + 1));
        p = t.concat(y, x);
    }
}
template <class T> void wavelet(int n) {
    auto value = []() -> T {
        int j = pick(8);
        if (!j) return std::numeric_limits<T>::min();
        if (j == 1) return std::numeric_limits<T>::max();
        if (j < 5) return T(j - 3);
        return T((std::uint64_t(rng()) << 32) | rng());
    };
    std::vector<T> a(n);
    for (auto &x : a)
        x = value();
    cp::DynamicWaveletMatrix<T> t(a);
    for (int j = 0; j < 3000; j++) {
        int op = pick(6), i = pick(a.size() + 1);
        T x = value();
        if (a.empty() || op < 2) {
            a.insert(a.begin() + i, x);
            t.insert(i, x);
        } else if (op == 2) {
            i = pick(a.size());
            auto got = t.erase(i);
            assert(a[i] == got);
            a.erase(a.begin() + i);
        } else if (op == 3) {
            i = pick(a.size());
            t.set(i, x);
            a[i] = x;
        } else {
            int r = pick(a.size() + 1);
            if (i > r) std::swap(i, r);
            std::vector<T> b(a.begin() + i, a.begin() + r);
            std::sort(b.begin(), b.end());
            assert(!t.kth_smallest(i, r, -1).first && !t.kth_largest(i, r, r - i).first);
            if (i < r) {
                int k = pick(r - i);
                assert(t.kth_smallest(i, r, k) == std::make_pair(true, b[k]) &&
                       t.kth_largest(i, r, k) == std::make_pair(true, b[b.size() - 1 - k]));
            }
            assert(t.range_freq(i, r, x) == std::lower_bound(b.begin(), b.end(), x) - b.begin());
            T y = value();
            if (y < x) std::swap(x, y);
            assert(t.range_freq(i, r, x, y) ==
                   std::count_if(b.begin(), b.end(), [&](T v) { return x <= v && v < y; }));
        }
        assert(t.size() == int(a.size()));
        if (!a.empty()) {
            int k = pick(a.size());
            assert(std::as_const(t).access(k) == a[k]);
        }
    }
    while (!a.empty()) {
        int i = pick(2) ? 0 : a.size() - 1;
        auto got = t.erase(i);
        assert(got == a[i]);
        a.erase(a.begin() + i);
    }
    t.insert(0, T(5));
    assert(t.access(0) == 5);
}
void plane() {
    cp::DynamicSegTree2D<cp::MaxMonoid<int>> t(-100, 100);
    std::map<std::pair<int, int>, int> points;
    for (int i = 0; i < 1600; i++) {
        int x = pick(40) - 20, y = pick(40) - 20, v = pick(80) - 40;
        if (i % 13 == 0) y = INT_MIN;
        if (i % 19 == 0) y = INT_MAX;
        if (pick(2)) {
            t.set(x, y, v);
            points[{x, y}] = v;
        } else {
            t.apply(x, y, v);
            if (points.count({x, y})) v = std::max(v, points[{x, y}]);
            points[{x, y}] = v;
        }
        assert(t.get(x, y) == v);
        int l = pick(40) - 20, r = l + pick(40);
        long long d = i % 5 ? pick(40) - 20 : INT_MIN, u = i % 7 ? d + pick(40) : 1LL + INT_MAX;
        int ans = INT_MIN;
        for (auto [p, w] : points) {
            if (l <= p.first && p.first < r && d <= p.second && p.second < u)
                ans = std::max(ans, w);
        }
        assert(t.prod(l, r, d, u) == ans);
    }
}
void rules() {
    using A = cp::IndexedAffineAction<>;
    using B = cp::AddMinCountAction<>;
    cp::DynamicLazySegTree<A> t(-25, 25);
    cp::LazySegTree<B> s(std::vector<B::S>(50, B::leaf(0)));
    std::vector<long long> a(50), b(50);
    for (int i = 0; i < 600; i++) {
        int l = pick(50), r = l + 1 + pick(50 - l);
        auto f = A::progression(l - 25, pick(10) - 5, pick(9) - 4);
        f.mul = pick(3) - 1;
        t.apply(l - 25, r - 25, f);
        int delta = pick(21) - 10;
        s.apply(l, r, delta);
        for (int j = l; j < r; j++) {
            a[j] = f.mul * a[j] + f.slope * (j - 25) + f.bias;
            b[j] += delta;
        }
        assert(t.all_prod().sum == std::accumulate(a.begin(), a.end(), 0LL));
        auto v = *std::min_element(b.begin(), b.end());
        assert(s.all_prod().min == v && s.all_prod().count == std::count(b.begin(), b.end(), v));
    }
    using C = cp::MaxSubarrayMonoid<>;
    cp::SqrtTree<C> u({C::leaf(-3), C::leaf(-1), C::leaf(4), C::leaf(-1), C::leaf(5)});
    assert(u.prod(0, 2).best == -1 && u.prod(0, 5).best == 8 && u.prod(0, 0).empty);
    cp::SqrtTree<cp::GcdMonoid<int>> gcd({8, 12, 20});
    assert(gcd.prod(0, 3) == 4);
}
int main() {
    for (int i = 0; i < 150; i++)
        static_tree(i);
    for (int i = 8; i < 15; i++)
        static_tree((1 << i) + 1);
    versions();
    plane();
    rules();
    wavelet<int>(0);
    wavelet<unsigned>(64);
    wavelet<long long>(65);
    wavelet<signed char>(1777);
}
