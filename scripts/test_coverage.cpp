#include <bits/stdc++.h>
#include "comb/fps.hpp"
#include "misc/tricks.hpp"
#include "graph/horn_sat.hpp"
#include "ds/extra/zdd.hpp"
#include "ds/extra/step_sum.hpp"
#include "misc/zobrist.hpp"
#include "string/extra/abundant_binary.hpp"
#include "linear/kronecker.hpp"
#include "number/tetration.hpp"
#include "number/square_representations.hpp"
#include "graph/contour_updates.hpp"
#include "linear/circulant.hpp"
#include "comb/extra/composite_recurrence.hpp"
#include "linear/infer_automaton.hpp"
#include "misc/finite_monoid.hpp"
#include "graph/asymmetric_trees.hpp"
#include "comb/permutation_group.hpp"
#include "comb/permutation_rank.hpp"
#include "ds/binary_lifting.hpp"
#include "misc/equal_square_grid.hpp"
#include "geometry/mod_real.hpp"
#include "number/binary_field.hpp"
#include "number/hurwitz.hpp"
#include "number/coprime_set.hpp"
#include "comb/extra/index_product.hpp"

using namespace std;
using namespace cp;
mt19937 rng(1234);
int pick(int n) {
    return rng() % n;
}

void grids() {
    for (int h = 2; h <= 25; h++)
        for (int w = 2; w <= 25; w++)
            for (int d = -2; d <= 2; d++) {
                int s = 2 * (h * w - 1) + d;
                auto a = equal_square_grid(h, w, s);
                bool ok = d == 0 || (abs(d) == 1 && (h % 2 || w % 2)) ||
                          (abs(d) == 2 && ((h % 2 && w % 4 == 0) || (w % 2 && h % 4 == 0)));
                assert(ok == !a.empty());
                if (!ok)
                    continue;
                vector<int> freq(h * w);
                for (int i = 0; i < h; i++)
                    for (int j = 0; j < w; j++) {
                        assert(++freq.at(a[i][j]) == 1);
                        if (i && j)
                            assert(a[i][j] + a[i - 1][j] + a[i][j - 1] + a[i - 1][j - 1] == s);
                    }
            }
    for (int n = 1; n <= 600; n++) {
        auto s = abundant_binary(n);
        assert((int)s.size() == n);
        for (int k = 1; k <= n; k++) {
            set<string> seen;
            for (int i = 0; i + k <= n; i++)
                seen.insert(s.substr(i, k));
            assert((int)seen.size() == min(1 << k, n - k + 1));
            if ((int)seen.size() == n - k + 1)
                break;
        }
    }
}
void contours() {
    for (int n = 1; n <= 60; n++) {
        ContourTree<> t(n);
        vector dist(n, vector<int>(n));
        for (int i = 1; i < n; i++) {
            int p = pick(i), w = pick(4);
            t.add_edge(p, i, w);
            for (int j = 0; j < i; j++)
                dist[i][j] = dist[j][i] = w + dist[p][j];
        }
        t.build();
        ContourUpdates<SumMonoid<int>> a(t);
        ContourUpdates<MaxMonoid<int>> b(t);
        vector<int> sum(n), mx(n, MaxMonoid<int>::e());
        for (int z = 0; z < 100; z++) {
            int v = pick(n), l = pick(10), r = l + pick(12), x = pick(50) - 25;
            a.apply(v, l, r, x);
            b.apply(v, l, r, x);
            for (int i = 0; i < n; i++) {
                if (l <= dist[v][i] && dist[v][i] < r)
                    sum[i] += x, mx[i] = max(mx[i], x);
                assert(a.get(i) == sum[i] && b.get(i) == mx[i]);
            }
        }
    }
}
void polynomials() {
    for (auto [n, g] : map<int, int>{{1, 0},
                                     {2, 0},
                                     {3, 2},
                                     {5, 2},
                                     {7, 3},
                                     {17, 3},
                                     {257, 3},
                                     {4, 0},
                                     {8, 0},
                                     {16, 0},
                                     {32, 0},
                                     {64, 0},
                                     {128, 0},
                                     {256, 0},
                                     {512, 0}}) {
        vector<mint> a(n), b(n), c(n);
        for (auto &v : a)
            v = pick(500);
        for (auto &v : b)
            v = pick(500);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                c[i * j % n] += a[i] * b[j];
        assert(index_product(a, b, g) == c);
    }
    for (int n = 1; n <= 35; n++) {
        FPS<mint> f{1};
        set<int> ex;
        for (int i = 0; i < n; i++) {
            int r = pick(n);
            ex.insert(r);
            f = f * FPS<mint>{-r, 1};
        }
        auto a = f.roots(42);
        assert(vector<mint>(ex.begin(), ex.end()) == a);
    }
    for (int m = 2; m <= 9; m++)
        for (int z = 0; z < 80; z++) {
            vector<int> a(1 + pick(6));
            for (int &x : a)
                x = pick(m);
            auto c = composite_recurrence(a, m);
            auto valid = [&](vector<int> v) {
                for (int i = v.size(); i < (int)a.size(); i++) {
                    int d = a[i];
                    for (int j = 0; j < (int)v.size(); j++)
                        d -= v[j] * a[i - j - 1];
                    if (d % m)
                        return false;
                }
                return true;
            };
            assert(valid(c));
            if (c.size()) {
                vector<int> v(c.size() - 1);
                int k = 1;
                for (auto x : v)
                    k *= m;
                for (int i = 0; i < k; i++) {
                    int y = i;
                    for (int &x : v)
                        x = y % m, y /= m;
                    assert(!valid(v));
                }
            }
        }
}
void families() {
    Zdd z;
    auto build = [&](int f) {
        int a = 0;
        for (int i = 0; i < 16; i++)
            if (f >> i & 1) {
                int u = 1;
                for (int j = 0; j < 4; j++)
                    if (i >> j & 1)
                        u = z.toggle(u, j);
                a = z.unite(a, u);
            }
        return a;
    };
    for (int t = 0; t < 400; t++) {
        int f = pick(65536), g = pick(65536), a = build(f), b = build(g), sub = 0, sup = 0;
        for (int i = 0; i < 16; i++)
            if (f >> i & 1)
                for (int j = 0; j < 16; j++)
                    if (g >> j & 1) {
                        if ((i & j) == i)
                            sub |= 1 << i;
                        if ((i & j) == j)
                            sup |= 1 << i;
                    }
        assert(z.subsets(a, b) == build(sub) && z.supersets(a, b) == build(sup));
        assert(z.count(a) == popcount(unsigned(f)) && z.symmetric_difference(a, b) == build(f ^ g));
        assert(z.intersect(a, b) == build(f & g) && z.difference(a, b) == build(f & ~g));
    }
    for (int t = 0; t < 400; t++) {
        int n = 6;
        HornSat h(n);
        vector<int> possible(1 << n, 1);
        for (int j = 0; j < 14; j++) {
            int mask = pick(1 << pick(n + 1)), v = pick(n + 1) - 1;
            vector<int> p;
            for (int i = 0; i < n; i++)
                if (mask >> i & 1)
                    p.push_back(i);
            h.imply(p, v);
            for (int i = 0; i < (1 << n); i++)
                if ((mask & i) == mask && (v < 0 || !(i >> v & 1)))
                    possible[i] = 0;
        }
        auto [ok, a] = h.solve();
        int ans = find(possible.begin(), possible.end(), 1) - possible.begin();
        assert(ok == (ans < (1 << n)));
        if (ok)
            for (int i = 0; i < n; i++)
                assert(a[i] == bool(ans >> i & 1));
    }
}
void arithmetic() {
    for (int n = 0; n < 5000; n++) {
        auto [x, y, z] = three_squares(n);
        int m = n;
        while (m && m % 4 == 0)
            m /= 4;
        if (m % 8 == 7)
            assert(x == -1 && y == -1 && z == -1);
        else
            assert(x * x + y * y + z * z == n);
        auto [a, b, c, d] = four_squares(n);
        assert(a * a + b * b + c * c + d * d == n);
        auto [p, q, r] = three_triangular(n);
        assert(p * (p + 1) + q * (q + 1) + r * (r + 1) == 2 * n);
        using H = Hurwitz<>;
        auto sample = []() {
            int parity = pick(2);
            auto f = [&]() { return 2 * pick(30) - 30 + parity; };
            return H(f(), f(), f(), f());
        };
        auto u = sample(), v = sample();
        if (v.norm())
            for (bool right : {false, true}) {
                auto [k, s] = H::divide(u, v, right);
                assert((right ? k * v : v * k) + s == u && s.norm() < v.norm());
            }
    }
    vector<int> a(257);
    for (int &x : a)
        x = 1 + pick(300);
    CoprimeSet s(a);
    for (int i = 0; i < 257; i++) {
        s.erase(i);
        vector<int> expected, actual;
        for (int j = i + 1; j < 257; j++)
            if (gcd(a[i], a[j]) == 1)
                expected.push_back(j);
        s.each(i, [&](int j) { actual.push_back(j); });
        assert(actual == expected);
    }
}
void groups() {
    assert(finite_monoid(2, {{{0, 0}, {}}, {{1, 1, 1}, {}}, {{0, 1, 0, 1}, {}}}).size() == 6);
    for (int n = 1; n <= 6; n++)
        for (int t = 0; t < 15; t++) {
            vector<int> e(n);
            iota(e.begin(), e.end(), 0);
            vector<vector<int>> g(1 + pick(3), e);
            for (auto &p : g)
                shuffle(p.begin(), p.end(), rng);
            PermutationGroup h(n, g);
            set<vector<int>> seen{e};
            vector<vector<int>> q{e};
            for (size_t i = 0; i < q.size(); i++)
                for (auto &p : g) {
                    auto v = q[i];
                    for (auto &x : v)
                        x = p[x];
                    if (seen.insert(v).second)
                        q.push_back(v);
                }
            size_t order = 1;
            for (int x : h.order_factors())
                order *= x;
            assert(order == seen.size());
            do {
                assert(h.contains(e) == seen.contains(e));
            } while (next_permutation(e.begin(), e.end()));
        }
    vector<int> cnt{0, 1, 0, 0, 0, 0, 0, 1, 1, 3, 6};
    for (int n = 1; n <= 10; n++) {
        int got = 0;
        asymmetric_trees(n, [&](const auto &edges) {
            assert(int(edges.size()) == n - 1);
            got++;
        });
        assert(got == cnt[n]);
    }
}
// 枚举所有小排列，以逐步走边、直接交换和字典序枚举为参照。
void permutation_checks() {
    using P = cp::Permutation;
    using R = cp::PermutationRank;
    assert(!P::valid({1, 1}) && !P::valid({-1}) && !P::valid({1}));
    for (int n = 0; n <= 8; n++) {
        auto p = P::identity(n);
        long long r = 0;
        do {
            assert(P::valid(p) && P::compose(p, P::inverse(p)) == P::identity(n));
            assert(R::rank(p) == r && R::unrank(n, r) == p);
            assert(R::from_lehmer(R::lehmer_code(p)) == p);
            long long inv = 0;
            for (int i = 0; i < n; i++)
                for (int j = 0; j < i; j++)
                    inv += p[j] > p[i];
            assert(R::inversions(p) == inv && P::sign(p) == (inv % 2 ? -1 : 1));
            auto target = p;
            shuffle(target.begin(), target.end(), rng);
            auto v = p;
            auto moves = P::swaps(p, target);
            assert(int(moves.size()) == P::min_swaps(p, target));
            for (auto [i, j] : moves)
                swap(v[i], v[j]);
            assert(v == target);
            auto [ok, s] = P::conjugator(p, target);
            assert(ok == P::conjugate(p, target));
            if (ok)
                assert(P::valid(s) && P::compose(s, p) == P::compose(target, s));
            auto ord = P::order(p);
            long long f = 1;
            for (auto [prime, e] : P::order_factors(p))
                while (e--)
                    f *= prime;
            assert(f == ord && P::pow(p, ord) == P::identity(n));
            long long k = pick(101) - 50;
            assert(P::pow(p, k) == function_pow(k < 0 ? P::inverse(p) : p, abs(k)));
            assert(P::apply(p, target, k) == P::compose(target, P::pow(p, k)));
            assert(P::pow(p, LLONG_MIN) == P::pow(p, LLONG_MIN % ord));
            auto [exists, q] = R::advance(p, 5);
            auto x = p;
            bool found = true;
            for (int i = 0; i < 5; i++)
                if (!next_permutation(x.begin(), x.end())) {
                    found = false;
                    break;
                }
            assert(exists == found && (!found || q == x));
            r++;
        } while (next_permutation(p.begin(), p.end()));
    }
    auto [ok, q] = R::advance(P::identity(30), ULLONG_MAX);
    assert(ok && P::valid(q));
    vector<int> a;
    for (int len : {43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97}) {
        int start = a.size();
        for (int i = 0; i < len; i++)
            a.push_back(start + (i + 1) % len);
    }
    assert(P::order(a) == -1 && P::order_factors(a).size() == 12);
    for (int n = 1; n <= 100; n++) {
        vector<int> b(n);
        for (int &x : b)
            x = pick(n);
        BinaryLifting<> jump(b);
        for (auto k : {0ULL, 1ULL, 27ULL, ULLONG_MAX}) {
            auto v = function_pow(b, k);
            for (int i = 0; i < n; i++)
                assert(v[i] == jump.jump(i, k));
        }
    }
}
int main() {
    permutation_checks();
    grids();
    contours();
    polynomials();
    families();
    arithmetic();
    groups();
}
