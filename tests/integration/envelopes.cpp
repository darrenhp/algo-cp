#include "envelopes.hpp"
#include <cassert>
#include <random>
using namespace std;

// Enumerate actual, possibly overlapping windows, independently of the DP.
void windows(int n, int len) {
    const int all = (1 << n) - 1;
    vector<int> cost(1 << n, n + 1);
    cost[0] = 0;
    for (int mask = 0; mask <= all; ++mask)
        for (int i = 0; i + len <= n; ++i) {
            int next = mask | (((1 << len) - 1) << i);
            cost[next] = min(cost[next], cost[mask] + 1);
        }
    for (int mask = 0; mask <= all; ++mask) {
        string s(n, 'A');
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) s[i] = 'b';
        vector<int> best(n + 1, n);
        for (int cover = 0; cover <= all; ++cover)
            if (cost[cover] <= n)
                best[cost[cover]] = min(best[cost[cover]], __builtin_popcount(mask & ~cover));
        for (int k = 0; k <= n; ++k) {
            if (k) best[k] = min(best[k], best[k - 1]);
            assert(change_case(s, k, len, true) == best[k]);
        }
    }
}

int main() {
    for (int n = 1; n <= 9; ++n)
        for (int len = 1; len <= n; ++len) windows(n, len);
    mt19937 rng(140);
    for (int rep = 0; rep < 2000; ++rep) {
        int n = 1 + rng() % 22;
        vector<int> a(n);
        for (int &x : a) x = int(rng() % 31) - 15;
        ll score = 0;
        for (int i = 0; i < n; ++i) {
            ll sum = 0;
            for (int j = i; j < n; ++j) {
                sum += (j - i + 1) * a[j];
                score = max(score, sum);
            }
        }
        assert(bowling(a) == score);
        vector<ll> t(a.begin(), a.end());
        int p = 1 + rng() % (n + 2);
        ll got = transport(t, p);
        sort(t.begin(), t.end());
        vector<ll> dp(n + 1, 1LL << 60);
        dp[0] = 0;
        while (p--) {
            for (int i = n; i >= 1; --i) {
                ll wait = 0;
                for (int j = i - 1; j >= 0; --j) {
                    wait += t[i - 1] - t[j];
                    dp[i] = min(dp[i], dp[j] + wait);
                }
            }
        }
        assert(got == dp[n]);
    }
    assert(bowling(vector<int>(200000, 10000000)) == 200001000000000000LL);
    assert(change_case(string(1000000, 'a'), 2, 400000, true) == 200000);
    cout << "Envelope and penalty recipes passed\n";
}
