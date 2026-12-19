#include "tests/seed.hpp"
#include <array>
#include "snippets/bit2d.hpp"
#include "snippets/range_tree.hpp"
#include "snippets/rectangle_add_sum.hpp"
#include "snippets/monoid.hpp"
#include "snippets/parallel_bs.hpp"
#include <random>

int main() {
    using M = cp::RectangleMoment<>;
    std::mt19937 rng(test_seed(0x31fa));
    for (int n = 0; n <= 32; n++) {
        std::vector<int> v(n);
        for (auto &a : v)
            a = rng() % 7;
        cp::MonoidBIT<cp::MaxMonoid<int>> mx(v);
        cp::Fenwick sum(v);
        assert(mx.size() == n && sum.size() == n);
        for (int r = 0; r <= n; r++) {
            assert(sum.sum(r) == std::accumulate(v.begin(), v.begin() + r, 0));
            assert(mx.prefix(r) ==
                   (r ? *std::max_element(v.begin(), v.begin() + r) : cp::MaxMonoid<int>::e()));
        }
        sum.reset();
        mx.reset();
        assert(sum.sum(n) == 0 && mx.prefix(n) == cp::MaxMonoid<int>::e());
        cp::range_kth_smallest kth(v);
        if (n) kth.add_query(0, n, n - 1);
        auto ans = kth.solve();
        assert(ans == kth.solve());
        if (n) assert(v[ans[0]] == *std::max_element(v.begin(), v.end()));
    }
    cp::RangeTree<> empty;
    empty.build();
    assert(empty.prefix(1, 1) == 0);
    empty.add_point(-1, 0);
    empty.build();
    empty.add(-1, 0, 4);
    assert(empty.sum(-1, 0, 0, 1) == 4);
    empty.add_point(-1, 0);
    empty.add_point(2, 2);
    empty.build();
    assert(empty.prefix(3, 3) == 0);
    empty.add(-1, 0, 7);
    empty.add(2, 2, 5);
    assert(empty.prefix(2, 3) == 7 && empty.prefix(3, 3) == 12);

    constexpr int N = 18;
    cp::RangeTree<M> sparse;
    cp::Fenwick2DRangeSum<long long> dense(N, N);
    cp::RectangleAddSum<> all;
    std::vector<std::array<int, 4>> rects;
    for (int i = 0; i < 500; i++) {
        int l = rng() % (N + 1), r = rng() % (N + 1), d = rng() % (N + 1), u = rng() % (N + 1);
        if (l > r) std::swap(l, r);
        if (d > u) std::swap(d, u);
        rects.push_back({l, r, d, u});
        if (i % 2 == 0)
            cp::rectangle_corners(l, r, d, u, 1,
                                  [&](int x, int y, int) { sparse.add_point(x - 9, y - 7); });
    }
    sparse.build();
    int i = 0;
    std::vector<long long> final;
    for (auto [l, r, d, u] : rects) {
        if (i++ % 2 == 0) {
            long long w = int(rng() % 21) - 10;
            dense.add_rect(l, d, r, u, w);
            all.add(l - 9, r - 9, d - 7, u - 7, w);
            cp::rectangle_corners(l - 9, r - 9, d - 7, u - 7, w, [&](int x, int y, long long v) {
                sparse.add(x, y, M::point(x, y, v));
            });
        } else {
            long long actual = 0;
            cp::rectangle_corners(l - 9, r - 9, d - 7, u - 7, 1, [&](int x, int y, int sign) {
                actual += sign * sparse.prefix(x, y).eval(x, y);
            });
            assert(actual == dense.sum(l, d, r, u));
        }
    }
    for (auto [l, r, d, u] : rects) {
        all.add_query(l - 9, r - 9, d - 7, u - 7);
        final.push_back(dense.sum(l, d, r, u));
    }
    assert(all.solve() == final && all.solve() == final);
}
