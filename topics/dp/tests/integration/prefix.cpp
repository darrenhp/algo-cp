#include "prefix.hpp"
#include <cassert>
#include <chrono>
#include <numeric>
#include <random>
using namespace std;

void test(unsigned long long seed) {
    mt19937_64 gen(seed);
    auto rnd = [&](int n) { return int(gen() % n); };
    int n = 1 + rnd(60), m = 1 + rnd(110);
    vector<int> h(n), a(n);
    for (auto [x, v] : views::zip(h, a)) {
        x = 1 + rnd(n);
        v = 1 + rnd(1000000000);
    }
    if (seed & 1) {
        ranges::iota(h, 1);
        ranges::shuffle(h, gen);
    }
    vector<long long> f(n);
    for (int i = 0; i < n; ++i) {
        f[i] = a[i];
        for (int j = 0; j < i; ++j)
            if (h[j] < h[i]) f[i] = max(f[i], f[j] + a[i]);
    }
    assert(flowers(h, a) == ranges::max(f));

    int vertices = 1 + rnd(n), alphabet = 1 + rnd(m);
    vector<Edge> edges(m);
    vector<int> dp(m, 1);
    for (int i = 0; i < m; ++i) {
        auto &[u, v, w] = edges[i];
        u = (i && rnd(2)) ? edges[i-1].v : rnd(vertices);
        v = rnd(vertices);
        w = rnd(alphabet);
        for (int j = 0; j < i; ++j)
            if (edges[j].v == u && edges[j].w < w) dp[i] = max(dp[i], dp[j] + 1);
    }
    assert(pathwalks(vertices, edges) == ranges::max(dp));
}
int main(int argc, char **argv) {
    using namespace chrono;
    vector<int> h(200000);
    ranges::iota(h, 1);
    assert(flowers(h, vector<int>(h.size(), 1000000000)) == 200000000000000LL);
    vector<Edge> loops;
    for (int i : views::iota(0, 100000)) loops.push_back({0, 0, i});
    assert(pathwalks(100000, loops) == 100000);
    auto start = argc > 1 ? stoull(argv[1]) : 0, seed = start;
    int duration = argc > 2 ? stoi(argv[2]) : 0;
    auto begin = steady_clock::now(), report = begin;
    do {
        if (steady_clock::now() >= report) {
            cout << duration_cast<seconds>(steady_clock::now()-begin).count() << "s seed " << seed << endl;
            report += minutes(5);
        }
        test(seed++);
    } while (duration ? steady_clock::now() < begin + seconds(duration) : seed < start + 1000);
    cout << "Prefix DP passed through seed " << seed-1 << endl;
}
