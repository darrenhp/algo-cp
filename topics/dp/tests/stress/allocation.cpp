#include "allocation.hpp"
#include "convex_convolution.hpp"
#include "minplus.hpp"
#include "threshold_allocation.hpp"
#include <chrono>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
using namespace std;
using T = long long;
using V = vector<T>;

void test(unsigned long long seed) {
    mt19937_64 g(seed);
    auto rnd = [&](int n) { return int(g() % n); };
    vector<int> cap(rnd(15));
    vector<V> a(cap.size());
    V best{0};
    int scale = rnd(2) ? 1 : 100000000;
    for (int i = 0; i < int(cap.size()); ++i) {
        int n = cap[i] = rnd(20);
        V cost(n + 1);
        for (int t = 1; t <= n; ++t) cost[t] = -T(rnd(8)) * scale;
        sort(cost.begin() + 1, cost.end());
        partial_sum(cost.begin(), cost.end(), cost.begin());
        a[i] = cost;
        V ref(best.size() + n, numeric_limits<T>::max());
        vector<int> want(ref.size()), ids;
        for (int j = 0; j < int(best.size()); ++j)
            for (int t = 0; t <= n; ++t)
                if (best[j] + cost[t] < ref[j + t]) {
                    ref[j + t] = best[j] + cost[t];
                    want[j + t] = j;
                }
        assert(cp::convex_minplus(best, cost, &ids) == ref && ids == want);
        assert(cp::minplus(best, cost, &ids) == ref && ids == want);
        best.swap(ref);
    }
    auto delta = [&](int i, int t) { return a.at(i).at(t) - a.at(i).at(t - 1); };
    auto gain = [&](int i, int t) { return -a.at(i).at(t); };
    auto verify = [&](const vector<int> &x, int k) {
        assert(x.size() == cap.size() && accumulate(x.begin(), x.end(), 0) == k);
        T sum = 0;
        for (int i = 0; i < int(x.size()); ++i) sum += gain(i, x[i]);
        assert(sum == -best[k]);
    };
    int k = rnd(best.size());
    verify(cp::allocate_threshold(cap, k, delta), k);
    auto [value, x] = cp::allocate_convex<T>(cap, k, delta);
    assert(value == best[k]);
    verify(x, k);
    T target = -best[k] + rnd(3) - 1;
    auto got = cp::allocate_at_least(cap, target, gain);
    auto it = lower_bound(best.begin(), best.end(), -target, greater<>());
    assert(bool(got) == (it != best.end()));
    if (got) verify(*got, it - best.begin());
}
int main(int argc, char **argv) {
    using namespace chrono;
    const T m = numeric_limits<T>::max();
    auto huge = cp::allocate_at_least({1, 1}, m, [&](int, int t) { return t * m; });
    assert(huge && *huge == vector<int>({1, 0}));
    auto mixed = cp::allocate_at_least({1}, 1, [&](int, int t) { return t * m; });
    assert(mixed && *mixed == vector<int>{1});
    auto start = argc > 1 ? stoull(argv[1]) : 0, seed = start;
    int duration = argc > 2 ? stoi(argv[2]) : 0;
    auto begin = steady_clock::now(), report = begin;
    do {
        if (steady_clock::now() >= report) {
            cout << duration_cast<seconds>(steady_clock::now() - begin).count() << "s seed " << seed
                 << endl;
            report += minutes(5);
        }
        test(seed++);
    } while (duration ? steady_clock::now() < begin + seconds(duration) : seed < start + 1000);
    cout << "Allocation passed through seed " << seed - 1 << endl;
}
