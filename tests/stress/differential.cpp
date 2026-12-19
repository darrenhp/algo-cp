// Optional extended differential run. Every case can be replayed by seed.
#include "hu_tucker.hpp"
#include "knuth.hpp"
#include "max_length_partition.hpp"
#include "monge_k_edges.hpp"
#include "monge_partition.hpp"
#include "segment_gains.hpp"
#include "window_partition.hpp"
#include <chrono>
#include <iostream>
#include <random>
#include <string>
using namespace std;
using T = long long;
using V = vector<T>;
constexpr T inf = 1LL << 60;

void check(unsigned long long seed) {
    mt19937_64 gen(seed);
    auto rnd = [&](int n) { return int(gen() % n); };
    int n = 1 + rnd(100), k = 1 + rnd(n), alphabet = 1 + rnd(10);
    // Any nonnegative adjacent Monge differences plus arbitrary endpoint potentials.
    vector<V> w(n + 1, V(n + 1));
    V x(n + 1), y(n + 1);
    int scale = rnd(2) ? 1 : 1000000;
    for (int i = 0; i <= n; ++i) {
        x[i] = 1LL * (rnd(alphabet) - alphabet / 2) * scale;
        y[i] = 1LL * (rnd(alphabet) - alphabet / 2) * scale;
    }
    int density = rnd(10);
    for (int l = n - 1; l >= 0; --l)
        for (int r = l + 2; r <= n; ++r)
            w[l][r] =
                w[l + 1][r] + w[l][r - 1] - w[l + 1][r - 1] + (rnd(10) < density ? rnd(alphabet) : 0);
    auto cost = [&](int l, int r) {
        assert(0 <= l && l < r && r <= n);
        return w[l][r] + x[l] + y[r];
    };
    V dp(n + 1, inf), maxdp(dp);
    dp[0] = maxdp[0] = 0;
    V a(x.begin(), x.end() - 1);
    for (int t = 1; t <= k; ++t) {
        V b(n + 1, inf), c(b);
        for (int r = t; r <= n; ++r) {
            T high = a[r - 1];
            for (int l = r - 1; l >= t - 1; --l) {
                high = max(high, a[l]);
                b[r] = min(b[r], dp[l] + cost(l, r));
                c[r] = min(c[r], maxdp[l] + (r - l) * high);
            }
        }
        dp.swap(b);
        maxdp.swap(c);
    }
    vector<int> cuts;
    auto verify = [&](T got, bool maxima = false) {
        T expected = maxima ? maxdp[n] : dp[n];
        assert(got == expected && int(cuts.size()) == k + 1 && cuts.front() == 0 && cuts.back() == n);
        for (int i = 1; i <= k; ++i) {
            int l = cuts[i - 1], r = cuts[i];
            assert(l < r && r <= n);
            got -= maxima ? (r - l) * *max_element(a.begin() + l, a.begin() + r) : cost(l, r);
        }
        assert(got == 0);
        cuts.clear();
    };
    verify(cp::monge_k_edges(n, k, cost, -(1LL << 40), 1LL << 40, &cuts));
    verify(cp::monge_partition<T>(n, k, cost, &cuts));
    verify(cp::window_partition<T>(n, k, cost, &cuts));
    verify(cp::max_length_partition(a, k, &cuts), true);
    V gains = cp::segment_gains(a), best(n + 1), ending(n + 1, -inf);
    for (T value : a)
        for (int j = n; j >= 1; --j) {
            ending[j] = max(ending[j], best[j - 1]) + value;
            best[j] = max(best[j], ending[j]);
        }
    assert(gains == best);
    V sum{0};
    for (T &value : a) {
        value = abs(value);
        sum.push_back(sum.back() + value);
    }
    cp::Knuth<T> slow(n, [&](int l, int r) { return sum[r + 1] - sum[l]; });
    assert(cp::hu_tucker(a) == slow.dp[0][n - 1]);
}
int main(int argc, char **argv) {
    using namespace chrono;
    unsigned long long seed = argc > 1 ? stoull(argv[1]) : 0;
    int seconds_to_run = argc > 2 ? stoi(argv[2]) : 0;
    auto start = steady_clock::now(), end = start + seconds(seconds_to_run);
    auto report = start;
    do {
        if (steady_clock::now() >= report) {
            cout << duration_cast<seconds>(steady_clock::now() - start).count() << "s seed " << seed
                 << endl;
            report += minutes(5);
        }
        check(seed++);
    } while (steady_clock::now() < end);
    cout << "passed through seed " << seed - 1 << endl;
}
