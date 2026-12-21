#include "fill_lis.hpp"
#include "lis_profile.hpp"
#include "ordered_matching.hpp"
#include <chrono>
#include <iostream>
#include <random>
#include <set>
#include <string>
using namespace std;
using V = vector<int>;

// Quadratic reference independent of patience sorting.
int length(const V &a, bool strict) {
    V f(a.size(), 1);
    int best = 0;
    for (int i = 0; i < int(a.size()); ++i) {
        for (int j = 0; j < i; ++j)
            if (strict ? a[j] < a[i] : a[j] <= a[i])
                f[i] = max(f[i], f[j] + 1);
        best = max(best, f[i]);
    }
    return best;
}
void test(unsigned long long seed) {
    mt19937_64 rng(seed);
    auto rnd = [&](int n) { return int(rng() % n); };
    int n = rnd(12);
    V a(n);
    for (int &x : a)
        x = rnd(7) - 3;
    vector<pair<int, int>> q;
    for (int i = 0; i < n; ++i)
        for (int v = -4; v <= 4; ++v)
            q.emplace_back(i, v);
    for (bool strict : {true, false}) {
        auto profile = cp::lis_profile(a, q, strict);
        int best = length(a, strict);
        assert(best == profile.length);
        for (int i = 0; i < n; ++i) {
            auto b = a;
            b.erase(b.begin() + i);
            V l, r;
            for (int j = 0; j < i; ++j)
                if (strict ? a[j] < a[i] : a[j] <= a[i])
                    l.push_back(a[j]);
            for (int j = i + 1; j < n; ++j)
                if (strict ? a[i] < a[j] : a[i] <= a[j])
                    r.push_back(a[j]);
            int left = length(l, strict) + 1, right = length(r, strict) + 1;
            assert(left == profile.left[i] && right == profile.right[i]);
            int kind = length(b, strict) < best ? 2 : left + right == best + 1;
            assert(kind == profile.kind[i]);
        }
        for (int j = 0; j < int(q.size()); ++j) {
            auto b = a;
            b[q[j].first] = q[j].second;
            assert(length(b, strict) == profile.answers[j]);
        }
    }
    const int hole = 99;
    int holes = 0;
    for (int &x : a)
        if (!rnd(3) && holes < 5)
            x = hole, ++holes;
    V pool(holes + rnd(3));
    for (int &x : pool)
        x = rnd(7) - 3;
    auto b = a;
    auto ids = cp::fill_lis(b, pool, hole);
    multiset<int> stock(pool.begin(), pool.end());
    for (int i = 0; i < n; ++i) {
        if (a[i] == hole) {
            auto it = stock.find(b[i]);
            assert(it != stock.end());
            stock.erase(it);
        } else
            assert(a[i] == b[i]);
    }
    for (int i = 1; i < int(ids.size()); ++i)
        assert(ids[i - 1] < ids[i] && b[ids[i - 1]] < b[ids[i]]);
    int opt = 0;
    sort(pool.begin(), pool.end());
    do {
        auto candidate = a;
        int k = 0;
        for (int &v : candidate)
            if (v == hole)
                v = pool[k++];
        opt = max(opt, length(candidate, true));
    } while (next_permutation(pool.begin(), pool.end()));
    assert(int(ids.size()) == opt && length(b, true) == opt);

    int m = rnd(16);
    vector<V> cost(n, V(m));
    for (auto &row : cost)
        for (int &v : row)
            v = rnd(13) - 6;
    auto value = [&](int i, int j) { return cost.at(i).at(j); };
    V order = {-1};
    auto got = cp::ordered_matching<int>(n, m, value, &order);
    assert(got == cp::ordered_matching<int>(n, m, value));
    if (n > m) {
        assert(!got.first && order.empty());
        return;
    }
    int total = 0;
    assert(int(order.size()) == n);
    for (int i = 0; i < n; ++i) {
        if (i)
            assert(order[i - 1] < order[i]);
        total += value(i, order[i]);
    }
    assert(got.first && total == got.second);
    V f(m + 1);
    for (int i = 0; i < n; ++i) {
        V next(m + 1, 1000000);
        for (int j = i; j < m; ++j)
            next[j + 1] = min(next[j], f[j] + value(i, j));
        f.swap(next);
    }
    assert(total == f[m]);
}
int main(int argc, char **argv) {
    using namespace chrono;
    auto seed = argc > 1 ? stoull(argv[1]) : 0;
    auto t = steady_clock::now(), report = t;
    int duration = argc > 2 ? stoi(argv[2]) : 0;
    auto start = seed;
    do {
        if (steady_clock::now() >= report) {
            cout << duration_cast<seconds>(steady_clock::now() - t).count() << "s seed " << seed << endl;
            report += minutes(5);
        }
        test(seed++);
    } while (duration ? steady_clock::now() < t + seconds(duration) : seed < start + 1000);
    cout << "Sequence witnesses passed through seed " << seed - 1 << endl;
}
