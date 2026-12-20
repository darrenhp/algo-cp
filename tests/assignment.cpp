#include "seed.hpp"
#include "snippets/matching/k_best_assignment.hpp"
#include <numeric>
#include <random>
#include <set>
using namespace std;
using Matrix = vector<vector<long long>>;

void check(int n, int m, const Matrix &a) {
    int r = min(n, m), c = max(n, m);
    vector<int> p(c);
    iota(p.begin(), p.end(), 0);
    set<pair<long long, vector<int>>> all;
    do {
        long long sum = 0;
        vector<int> mate(n, -1);
        for (int i = 0; i < r; ++i) {
            int u = n > m ? p[i] : i, v = n > m ? i : p[i];
            mate[u] = v;
            sum += a[u][v];
        }
        all.emplace(sum, mate);
    } while (next_permutation(p.begin(), p.end()));

    auto verify = [&](const auto &x, bool maximum) {
        assert(all.count({x.opt, x.mate}) && int(x.f.size()) == n && int(x.g.size()) == m);
        assert(x.opt == (maximum ? all.rbegin()->first : all.begin()->first));
        long long dual =
            accumulate(x.f.begin(), x.f.end(), 0LL) + accumulate(x.g.begin(), x.g.end(), 0LL);
        assert(dual == x.opt);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j) {
                auto d = x.f[i] + x.g[j] - a[i][j];
                assert(maximum ? d >= 0 : d <= 0);
                if (x.mate[i] == j) assert(d == 0);
            }
    };
    verify(cp::assignment::solve(n, m, a), false);
    verify(cp::assignment::maximize(n, m, a), true);
    if (n || !m) {
        verify(cp::assignment::solve(a), false);
        verify(cp::assignment::maximize(a), true);
    }
    cp::best_assignments<long long> q(n, m, a, 1000000);
    while (!q.finished()) {
        auto x = q.yield();
        assert(!all.empty() && x.opt == all.begin()->first);
        assert(int(x.f.size()) == n && int(x.g.size()) == m);
        assert(all.erase({x.opt, x.mate}));
    }
    assert(all.empty());
}
int main() {
    mt19937 rng(test_seed(267188));
    for (int n = 0; n <= 5; ++n)
        for (int m = 0; m <= 5; ++m) {
            Matrix a(n, vector<long long>(m));
            check(n, m, a);
            for (int t = 0; t < 5; t++) {
                for (auto &row : a)
                    for (auto &w : row) w = int(rng() % 11) - 5;
                check(n, m, a);
            }
        }
    // Banned edges must stay forbidden even when costs exceed max()/4.
    cp::KBestAssignment floating(std::vector<std::vector<double>>{{0, 1e308}});
    assert(floating.yield().opt == 0);
    assert(floating.yield().opt == 1e308);
    assert(floating.finished());
    const Matrix extreme{{numeric_limits<long long>::min()}};
    assert(cp::assignment::maximize(extreme).opt == extreme[0][0]);
    cp::KBestAssignment k(extreme);
    assert(k.yield().opt == extreme[0][0] && k.finished());
}
