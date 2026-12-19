#include "snippets/fenwick_monoid.hpp"
#include <algorithm>
#include <iostream>
long long best(long long a, long long b) {
    return std::max(a, b);
}
long long zero() {
    return 0;
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> h(n);
    for (int &x : h) {
        std::cin >> x;
        --x;
    }
    cp::FenwickMonoid<long long, best, zero> t(n);
    for (int x : h) {
        long long beauty;
        std::cin >> beauty;
        t.apply(x, t.prefix(x) + beauty);
    }
    std::cout << t.prefix(n) << '\n';
}
