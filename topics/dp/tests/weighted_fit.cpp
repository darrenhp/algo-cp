#include "isotonic_l1.hpp"
#include <climits>
#include <iostream>
#include <random>
using namespace std;
using V = vector<int>;
int main() {
    mt19937 gen(713);
    for (int test = 0; test < 3000; ++test) {
        int n = gen() % 30;
        V a(n), l(n), r(n);
        for (int i = 0; i < n; ++i) {
            a[i] = int(gen() % 11) - 5;
            l[i] = 1 + gen() % 50;
            r[i] = 1 + gen() % 50;
        }
        auto check = [&](const V &fit) {
            assert(is_sorted(fit.begin(), fit.end()) && fit.size() == a.size());
            V dp(11);
            int sum = 0;
            for (int i = 0; i < n; ++i) {
                auto cost = [&](int x) { return max((a[i] - x) * l[i], (x - a[i]) * r[i]); };
                sum += cost(fit[i]);
                for (int j = 0; j <= 10; ++j) {
                    dp[j] += cost(j - 5);
                    if (j)
                        dp[j] = min(dp[j], dp[j - 1]);
                }
            }
            assert(sum == dp.back());
        };
        check(cp::isotonic_asymmetric(a, l, r));
        r = l;
        check(cp::isotonic_l1(a, l));
        l = r = V(n, 1);
        check(cp::isotonic_l1(a));
    }
    assert((cp::isotonic_l1(V{5, 2, 1}, V{INT_MAX, INT_MAX, INT_MAX}) == V{2, 2, 2}));
    cout << "3000 asymmetric isotonic rounds passed\n";
}
