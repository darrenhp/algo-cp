#include "snippets/top_k.hpp"
#include <iostream>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, k;
    std::cin >> n >> m >> k;
    cp::SmallestSum<int> t(k);
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) {
        std::cin >> a[i];
        if (i >= m) t.erase(a[i - m]);
        t.insert(a[i]);
        if (i + 1 >= m) std::cout << t.sum() << (i + 1 == n ? '\n' : ' ');
    }
}
