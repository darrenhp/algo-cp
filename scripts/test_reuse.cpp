#include "comb/min25.hpp"
#include "comb/modint.hpp"
#include "comb/sieve.hpp"
#include "number/integer_tools.hpp"
#include "ds/range_tree.hpp"
#include "dp/minplus.hpp"
#include "comb/runtime_mod.hpp"
#include "number/runtime_mod64.hpp"
#include "game/nimber.hpp"
#include "dp/unimodal.hpp"
#include "ds/actions.hpp"
#include "ds/affine_sum.hpp"
#include "ds/fenwick.hpp"
#include "ds/lazy_segtree.hpp"
#include "ds/monoid.hpp"
#include "ds/prefix_sums.hpp"
#include "ds/range_fenwick.hpp"
#include "ds/range_segtree.hpp"
#include "graph/structure/four_cycles.hpp"
#include "graph/tree/connected_intervals.hpp"
#include "graph/tree/hld.hpp"
#include "number/lattice_count.hpp"
#include "string/suffix_array.hpp"
#include "string/trie_failure.hpp"
#include "string/z_function.hpp"
#include <bits/stdc++.h>

using namespace std;
mt19937 gen(712345);
int rnd(int n) {
    return gen() % n;
}
void check_strings() {
    for (int n = 0; n <= 10; ++n)
        for (int mask = 0; mask < (1 << n); ++mask) {
            string s;
            for (int i = 0; i < n; ++i)
                s += 'a' + (mask >> i & 1);
            cp::SuffixArray sa(s);
            int k = rnd(n + 1);
            auto ranks = sa.substring_ranks(k);
            vector<string> words;
            vector<int> periods;
            for (int l = 0; l <= n; ++l) {
                if (l && s.substr(l) == s.substr(0, n - l))
                    periods.push_back(l);
                for (int r = l; r <= n; ++r) {
                    int d = 1;
                    while (d < r - l && s.substr(l, d) != s.substr(r - d, d))
                        ++d;
                    assert(sa.shortest_border(l, r) == min(r - l, d));
                    if (r > l && r - l <= k)
                        words.push_back(s.substr(l, r - l));
                }
            }
            assert(cp::periods(s) == periods);
            erase_if(periods, [&](int d) { return n % d; });
            assert(cp::periods(s, true) == periods);
            ranges::sort(words);
            words.erase(unique(words.begin(), words.end()), words.end());
            for (int i = 0; i < n; ++i)
                for (int d = 1; d <= k && i + d <= n; ++d)
                    assert(ranks[i][d] == ranges::lower_bound(words, s.substr(i, d)) - words.begin());
            string t(s.rbegin(), s.rend());
            cp::StringCompare c({s, t, ""});
            auto table = cp::all_pairs_lcp(s, t);
            for (int i = 0; i <= n; ++i)
                for (int j = 0; j <= n; ++j) {
                    int len = 0;
                    while (i + len < n && j + len < n && s[i + len] == t[j + len])
                        ++len;
                    if (i < n && j < n)
                        assert(table[i][j] == len);
                    assert(c.lcp({0, i, n}, {1, j, n}) == len);
                    string a = s.substr(i) + t.substr(0, j), b = t.substr(j) + s.substr(0, i);
                    assert(c.compare_concat({{0, i, n}, c.whole(2), {1, 0, j}},
                                            {{1, j, n}, {0, 0, i}}) == (a > b) - (a < b));
                }
        }
    cp::PeriodicTail<long long> a({3, 5, 8, 10, 13}, true), b({8, 2, 3, 2, 3});
    assert(a[1000000] == 2500003 && b[1000000] == 3);
    for (int it = 0; it < 300; ++it) {
        vector<vector<pair<int, int>>> g(1);
        vector<string> key{""};
        for (int j = 0; j < 100; ++j) {
            int u = rnd(g.size()), c = rnd(6);
            string s = key[u] + char(c);
            if (ranges::find(key, s) != key.end())
                continue;
            g[u].emplace_back(g.size(), 1000000 * c - 7);
            g.emplace_back();
            key.push_back(s);
        }
        auto fail = cp::trie_failure(g);
        assert(fail[0] == -1);
        for (int i = 1; i < int(g.size()); ++i) {
            int best = 0;
            for (int j = 1; j < int(g.size()); ++j)
                if (i != j && key[i].ends_with(key[j]) && key[j].size() > key[best].size())
                    best = j;
            assert(fail[i] == best);
        }
    }
}
struct Join {
    using S = string;
    static S e() { return {}; }
    static S op(S a, S b) { return a + b; }
};
template <class T> concept HasExtrema = requires(T t) { t.min(0, 1); t.max(0, 1); };
void check_lazy_inputs() {
    using A = cp::AffineSumAction<>;
    cp::LazySegTree<A> zero(5), inactive(5, A::e());
    zero.add(0, 5, 3);
    assert(zero.size() == 5 && zero.sum(0, 5) == 15 && zero.all_prod().len == 5);
    assert(inactive.all_prod().len == 0);
    assert(cp::connected_intervals(4, {}) == 4);
    assert(cp::connected_intervals(4, {{0, 1}, {1, 2}, {2, 3}}) == 10);

    cp::RangeSegTree empty(0), single({42}), filled(4, 1);
    static_assert(is_same_v<decltype(filled), cp::RangeSegTree<long long>>);
    static_assert(HasExtrema<decltype(filled)>);
    static_assert(!HasExtrema<cp::RangeSegTree<cp::mint>> && !HasExtrema<cp::AffineSum<>>);
    empty.add(0, 0, 9);
    assert(empty.sum(0, 0) == 0 && empty.min(0, 0) == LLONG_MAX && empty.max(0, 0) == LLONG_MIN);
    assert(single.size() == 1 && single.get(0) == 42 && filled.sum(0, 4) == 4);
    cp::RangeSegTree big(vector<int>{INT_MAX, INT_MAX});
    assert(big.sum(0, 2) == 2LL * INT_MAX);
    big.assign(0, 2, 0);
    big.add(1, -7);
    assert(big.min(0, 2) == -7 && big.max(0, 2) == 0);

    vector<int> a{1, 2, 3, 4, 5};
    cp::LazySegTree<A> t(a);
    t.assign(0, 4, 0);
    t.add(1, 4, 3);
    t.mul(2, 5, -2);
    t.set(1, 7);
    t.set(4, A::leaf(-1));
    assert(t.sum(0, 5) == -6 && t.get(1).len == 1 && t.get(4).sum == -1);
    using Index = cp::IndexedAffineAction<>;
    cp::LazySegTree<Index> indexed(a);
    indexed.set(3, 10);
    indexed.apply(1, 5, Index::progression(1, 7, 2));
    assert(indexed.get(3).sum == 21 && indexed.sum(0, 5) == 61);
    auto odds = cp::make_lazy_segtree<Index>(a | views::filter([](int x) { return x % 2; }));
    odds.apply(0, 3, Index::progression(0, 1, 2));
    assert(odds.sum(0, 3) == 18 && odds.get(2).index_sum == 2);
    cp::LazySegTree<cp::FlipInversions> bits(vector<int>{1, 0, 1, 0});
    bits.apply(0, 4, true);
    assert(bits.prod(0, 4).inv == 1);
    vector<long long> raw{-1, 1LL << 35, 3};
    auto check_mod = [](auto mod) {
        assert(mod.sum(0, 1) == 6 && mod.sum(1, 2) == (1LL << 35) % 7);
        mod.assign(0, 3, -2);
        mod.mul(1, 3, -3);
        mod.add(0, 2, 4);
        mod.set(2, -1);
        assert(mod.sum(0, 1) == 2 && mod.sum(1, 2) == 3 && mod.sum(0, 3) == 4);
    };
    check_mod(cp::AffineSum<7>(raw));
    check_mod(cp::RangeSegTree<cp::ModInt<7>>(raw));
    check_mod(cp::LazySegTree<cp::ModAffineSumAction<7>>(raw));
    cp::AffineSum<> f({1, 2, 3});
    f.apply(1, 3, -1, 2);
    assert(f.get(2) == 998244352 && f.sum(0, 3) == 0);
}
void check_ranges() {
    using A = cp::RangeStatsAction<>;
    using M = cp::TopTwoMonoid<int>;
    assert((cp::all_except<Join>({"a", "b", "c"}) == vector<string>{"bc", "ac", "ab"}));
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rnd(30);
        vector<long long> a(n);
        cp::LazySegTree<A> st(a);
        cp::RangeSegTree numeric(a);
        for (int it = 0; it < 100; ++it) {
            int l = rnd(n), r = l + 1 + rnd(n - l);
            A::F f{rnd(3) - 1, rnd(9) - 4};
            st.apply(l, r, f);
            numeric.affine(l, r, f.a, f.b);
            for (int i = l; i < r; ++i)
                a[i] = a[i] * f.a + f.b;
            l = rnd(n);
            r = l + 1 + rnd(n - l);
            auto s = st.prod(l, r);
            auto [sum, mn, mx] = numeric.prod(l, r);
            assert(sum == s.sum && mn == s.lo && mx == s.hi);
            auto first = a.begin() + l, last = a.begin() + r;
            assert(s.sum == accumulate(first, last, 0LL) && s.sum == cp::PrefixSum<>(a).sum(l, r));
            assert(s.lo == *min_element(first, last) && s.argmin == min_element(first, last) - first);
            assert(s.hi == *max_element(first, last) && s.argmax == max_element(first, last) - first);
        }
        vector<vector<int>> v(n, vector<int>(n));
        M::S m = M::e();
        vector<pair<int, int>> items;
        for (auto &row : v) {
            auto z = M::e();
            for (int &x : row) {
                x = rnd(10);
                int k = rnd(6);
                items.emplace_back(x, k);
                z = M::op(z, M::leaf(x, k));
            }
            m = M::op(m, z);
        }
        ranges::stable_sort(items, {}, &pair<int, int>::first);
        set<int> keys;
        int i = 0;
        for (auto x : items)
            if (keys.insert(x.second).second && i < 2) {
                assert(m.best[i] == x);
                ++i;
            }
        assert(m.size == i);
        cp::PrefixSum2D<> p(v);
        for (int j = 0; j < 50; ++j) {
            int u = rnd(n + 1), d = u + rnd(n + 1 - u), l = rnd(n + 1), r = l + rnd(n + 1 - l);
            int total = 0;
            for (int x = u; x < d; ++x)
                for (int y = l; y < r; ++y)
                    total += v[x][y];
            assert(p.sum(u, d, l, r) == total);
        }
    }
}
void check_graph() {
    for (int mask = 0; mask < (1 << 15); ++mask) {
        cp::FourCycles g(6);
        int bits[6] = {}, id = 0;
        for (int i = 0; i < 6; ++i)
            for (int j = 0; j < i; ++j)
                if (mask >> id++ & 1) {
                    g.add(i, j);
                    bits[i] |= 1 << j;
                    bits[j] |= 1 << i;
                }
        int count = 0;
        for (unsigned s = 0; s < 64; ++s)
            if (popcount(s) == 4) {
                bool ok = true;
                for (int i = 0; i < 6; ++i)
                    if (s >> i & 1)
                        ok &= popcount(s & bits[i]) == 3;
                count += ok;
            }
        assert(count == g.count_k4());
    }
}
void check_lattice() {
    assert(cp::lattice_count({{1, 1, 0}, {-1, -1, 0}}) == 0);
    assert(cp::lattice_count({{-1, 0, 0}, {0, -1, 0}, {1, 1, 1000000000}}) == 500000001500000001LL);
    for (int t = 0; t < 5000; ++t) {
        vector<tuple<long long, long long, long long>> h{{1, 0, 8}, {-1, 0, 8}, {0, 1, 8}, {0, -1, 8}};
        for (int j = rnd(15); j > 0; --j)
            h.emplace_back(rnd(13) - 6, rnd(13) - 6, rnd(51) - 15);
        int count = 0;
        for (int x = -8; x <= 8; ++x)
            for (int y = -8; y <= 8; ++y) {
                bool ok = true;
                for (auto [a, b, c] : h)
                    ok &= a * x + b * y <= c;
                count += ok;
            }
        assert(cp::lattice_count(h) == count);
    }
}
void check_prime_and_nimber() {
    using R = cp::RuntimeMod64<7>;
    using S = cp::RuntimeMod<7>;
    R::set_mod(17);
    vector<bool> prime(1000001, true);
    prime[0] = prime[1] = false;
    for (int p = 2; p <= 1000; ++p)
        if (prime[p])
            for (int x = p * p; x <= 1000000; x += p)
                prime[x] = false;
    for (int n = 0; n <= 1000000; ++n)
        assert(cp::is_prime64(n) == prime[n]);
    assert(R::mod() == 17);
    assert(!cp::is_prime64(341550071728321ULL));
    assert(!cp::is_prime64(3825123056546413051ULL));
    assert(!cp::is_prime64(UINT64_MAX));
    static_assert(!cp::is_prime64(-59));
    for (int p = 2; p <= 500; ++p) {
        S::set_mod(p);
        R::set_mod(p);
        if (!prime[p]) {
            auto rejected = [](auto v) {
                try {
                    (void)v.sqrt();
                } catch (const invalid_argument &) {
                    return true;
                }
                return false;
            };
            assert(rejected(S(0)) && rejected(R(1)));
            continue;
        }
        vector<int> root(p, -1);
        for (int x = 0; x <= p / 2; ++x)
            root[x * x % p] = x;
        for (int a = 0; a < p; ++a) {
            auto r = R(a).sqrt();
            auto s = S(a).sqrt();
            assert(bool(r) == (root[a] >= 0) && bool(s) == bool(r));
            if (r)
                assert(r->val() == uint64_t(root[a]) && s->val() == root[a]);
        }
    }
    constexpr auto p = 18446744073709551557ULL;
    static_assert(cp::is_prime64(p));
    using F = cp::ModInt64<p>;
    R::set_mod(p);
    for (int i = 0; i < 1000; ++i) {
        uint64_t x = (uint64_t(gen()) << 32) | gen();
        x %= p;
        auto expected = min<uint64_t>(x, p - x);
        assert((F(x) * F(x)).sqrt().value().val() == expected);
        assert((R(x) * R(x)).sqrt().value().val() == expected);
    }
    using N = cp::Nimber64;
    assert(N::solve_quadratic(1, 1ULL << 63).empty());
    auto rand_nim = []() { return N((uint64_t(gen()) << 32) | gen()); };
    for (int i = 0; i < 1024; ++i) {
        N a = i % 4 ? rand_nim() : N(0), x = rand_nim(), b = x * x + a * x;
        auto roots = N::solve_quadratic(a, b);
        assert(roots.size() == (a ? 2 : 1));
        assert(ranges::find(roots, x) != roots.end());
        assert(ranges::find(roots, x + a) != roots.end());
        for (auto y : roots)
            assert(y * y + a * y == b);
    }
}

void check_triples() {
    using T = long long;
    for (int it = 0; it < 4000; ++it) {
        int n = rnd(31);
        vector<array<T, 3>> a(n);
        vector<T> dp{0};
        for (auto &row : a) {
            for (T &x : row)
                x = rnd(51) - 25;
            vector<T> ndp(dp.size() + 2, LLONG_MAX);
            for (int i = 0; i < int(dp.size()); ++i)
                for (int d = 0; d < 3; ++d)
                    ndp[i + d] = min(ndp[i + d], dp[i] + row[d]);
            dp.swap(ndp);
        }
        cp::TripleMinPlus<T> ans(a);
        for (int k = 0; k <= 2 * n; ++k) {
            auto choice = ans.restore(k);
            assert(ans[k] == dp[k] && int(choice.size()) == n);
            T val = 0;
            for (int i = 0; i < n; ++i) {
                assert(0 <= choice[i] && choice[i] <= 2);
                val += a[i][choice[i]];
            }
            assert(val == ans[k] && accumulate(choice.begin(), choice.end(), 0) == k);
        }
    }
}

void check_sparse_updates() {
    cp::RangeTree<long long, long long> tree;
    vector<array<int, 5>> ops;
    for (int i = 0; i < 500; ++i) {
        int l = rnd(17) - 8, r = l + rnd(9), d = rnd(17) - 8, u = d + rnd(9);
        for (int x : {l, r})
            for (int y : {d, u})
                tree.add_point(x, y);
        ops.push_back({l, r, d, u, rnd(51) - 25});
    }
    tree.build();
    map<pair<int, int>, long long> brute;
    for (auto [l, r, d, u, w] : ops) {
        tree.add(l, d, w);
        tree.add(r, u, w);
        tree.add(l, u, -w);
        tree.add(r, d, -w);
        for (int x = l; x < r; ++x)
            for (int y = d; y < u; ++y)
                brute[{x, y}] += w;
        for (int x : {l, r, rnd(31) - 15})
            for (int y : {d, u, rnd(31) - 15})
                assert((tree.prefix(x + 1, y + 1) == brute[{x, y}]));
    }
}

void check_denominators() {
    for (int n = -60; n <= 60; ++n)
        for (int q = -65; q <= 65; ++q)
            for (int b : {-20, -1, 0, 1, 20})
                for (bool up : {false, true}) {
                    auto [from, to] =
                        up ? cp::ceil_denominators(n, q, b) : cp::floor_denominators(n, q, b);
                    int count = 0;
                    for (int x = min(b, -1); x <= max(b, 1); ++x)
                        if (x && ((b < 0 && x < 0) || (b > 0 && x > 0))) {
                            auto value = up ? ceil(double(n) / x) : floor(double(n) / x);
                            assert((from <= x && x <= to) == (value == q));
                            count += value == q;
                        }
                    assert(count == max(0LL, to - from + 1));
                }
    assert(cp::floor_denominators(LLONG_MIN, 1, LLONG_MIN).first == LLONG_MIN);
    assert(cp::ceil_denominators(LLONG_MIN, LLONG_MIN).second == 1);
    assert(cp::floor_denominators(LLONG_MAX, 0).second == 0);
}

void check_factor_type_counts() {
    using Type = vector<int>;
    using Mod = cp::ModInt<7>;
    cp::Sieve sieve(100000);
    map<Type, long long> expected;
    for (int n = 0; n <= 100000; ++n) {
        if (n) {
            Type type;
            for (auto [p, exponent] : sieve.factor_powers(n)) type.push_back(exponent);
            ranges::sort(type, greater<>{});
            ++expected[type];
        }
        if (n > 1000 && n % 1000) continue;
        assert(cp::Min25<long long>(n).count_by_factor_type() == expected);
        map<Type, Mod> reduced;
        for (auto &[type, count] : expected)
            if (count % 7) reduced[type] = count;
        assert(cp::Min25<Mod>(n).count_by_factor_type() == reduced);
    }
    // 对每个降序指数序列，其最小代表由最小的若干个质数依次取这些幂得到。
    // 枚举所有最小代表，独立核对大范围内应出现的类型集合。
    constexpr long long bound = 1'000'000'000;
    auto counts = cp::Min25<long long>(bound).count_by_factor_type();
    const auto &primes = sieve.prime_list();
    Type type;
    size_t types = 0;
    auto visit = [&](this auto &&self, long long limit, int largest) -> void {
        assert(counts.contains(type));
        ++types;
        int p = primes[type.size()];
        for (int e = 1; e <= largest && limit >= p; ++e) {
            limit /= p;
            type.push_back(e);
            self(limit, e);
            type.pop_back();
        }
    };
    visit(bound, 30);
    assert(types == 1274 && counts.size() == types);
    assert(counts.at({}) == 1 && counts.at({1}) == 50'847'534);
    long long total = 0, squares = 0;
    for (const auto &[type, count] : counts) {
        total += count;
        if (ranges::all_of(type, [](int e) { return e % 2 == 0; })) squares += count;
    }
    assert(total == bound && squares == 31622);
}

void check_fenwick() {
    mt19937 rng(6741);
    auto pick = [&](int n) { return int(rng() % n); };
    for (int n = 0; n <= 45; ++n) {
        vector<int> a(n);
        for (int &x : a) x = pick(101) - 50;
        cp::FenwickMin<int> lo(a);
        cp::FenwickMax<int> hi(a);
        cp::FenwickMinMax<int> both(a);
        cp::Fenwick sum(a);
        cp::RangeFenwick<long long> range(a);
        auto check = [&](int l, int r) {
            auto [u, v] = minmax_element(a.begin() + l, a.begin() + r);
            int mn = l == r ? INT_MAX : *u, mx = l == r ? INT_MIN : *v;
            assert(lo.prod(l, r) == mn && hi.prod(l, r) == mx);
            assert(both.prod(l, r) == make_pair(mn, mx));
            if (l < r) {
                assert(lo.query(l, r - 1) == mn && hi.query(l, r - 1) == mx);
                assert(both.query(l, r - 1) == make_pair(mn, mx));
            }
            int s = accumulate(a.begin() + l, a.begin() + r, 0);
            assert(sum.sum(l, r) == s && range.sum(l, r) == s);
        };
        for (int l = 0; l <= n; ++l)
            for (int r = l; r <= n; ++r) check(l, r);
        for (int step = 0; step < 120; ++step) {
            int l = pick(n + 1), r = l + pick(n - l + 1), x = pick(61) - 30;
            range.add(l, r, x);
            for (int i = l; i < r; ++i) {
                a[i] += x;
                lo.update(i, a[i]);
                hi.set(i, a[i]);
                both.update(i, a[i]);
                sum.set(i, a[i]);
            }
            if (n) {
                int i = pick(n);
                if (step % 2) both.chmin(i, x);
                else both.chmax(i, x);
                a[i] = step % 2 ? min(a[i], x) : max(a[i], x);
                assert(both.get(i) == a[i]);
                lo.set(i, a[i]);
                hi.update(i, a[i]);
                range.set(i, a[i]);
                sum.set(i, a[i]);
                assert(sum.get(i) == a[i] && range.get(i) == a[i]);
            }
            check(l, r);
            check(0, n);
            auto over = ranges::find_if(a, [&](int y) { return y > x; });
            assert(hi.max_right([&](int mx) { return mx <= x; }) == over - a.begin());
            assert(both.prefix(r) == make_pair(lo.prefix(r), hi.prefix(r)));
        }
        range.reset();
        for (int i = 0; i < n; ++i) range.add(i, n, i % 3);
        int total = range.sum(n);
        assert(range.kth(-1) == n && range.kth(total) == n);
        for (int i = 0, x = 0, k = 0; i < n; ++i) {
            x += i % 3;
            for (int j = 0; j < x; ++j) assert(range.kth(k++) == i);
        }
    }
    cp::FenwickMinMax<int> both(5);
    both.update(2, -3);
    assert(both.query(0, 4) == make_pair(-3, 0));
    both.init(3, 7);
    assert(both.prefix(3) == make_pair(7, 7));
    // 赋值前后的值、查询结果都可表示，中途做差却可能越界。
    cp::Fenwick<long long> point(vector<long long>{LLONG_MIN, 0, 0, 0});
    point.set(0, LLONG_MAX);
    assert(point.get(0) == LLONG_MAX);
    point.set(0, LLONG_MIN);
    assert(point.sum(0, 4) == LLONG_MIN);
    cp::Fenwick<long long> cancel(vector<long long>{LLONG_MAX, 0, -LLONG_MAX, LLONG_MAX});
    assert(cancel.get(3) == LLONG_MAX);
    cp::RangeFenwick<long long> wide(vector<long long>{LLONG_MIN, LLONG_MAX, 0});
    assert(wide.sum(2) == -1 && wide.get(1) == LLONG_MAX);
    wide.reset();
    wide.add(1, 2, LLONG_MIN);
    wide.set(1, LLONG_MAX);
    assert(wide.sum(3) == LLONG_MAX && wide.get(2) == 0);
    cp::TreeSum tree(3);
    tree.add(0, 1);
    tree.add(1, 2);
    tree.work({1, 2, 3});
    tree.apply_path(0, 2, 5);
    tree.set(1, -2);
    assert(tree.prod_path(0, 2) == 12);
    tree.work();
    assert(tree.prod_path(0, 2) == 0);
}

int main() {
    check_lazy_inputs();
    check_fenwick();
    check_factor_type_counts();
    check_denominators();
    check_sparse_updates();
    check_triples();
    check_prime_and_nimber();
    for (int i = -100; i <= 100; ++i) {
        int calls = 0;
        auto [x, y] = cp::golden_search(-50., 50., [&](double t) {
            ++calls;
            return (t - i) * (t - i);
        });
        assert(calls == 66 && abs(x - clamp(i, -50, 50)) < 1e-5 && y == (x - i) * (x - i));
    }
    check_strings();
    check_ranges();
    check_graph();
    check_lattice();
}
