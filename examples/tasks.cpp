#include "sets.hpp"
using namespace comb;

// The two rows give each worker's number of plans for each exact task set.
int main() {
    int k;
    std::cin >> k;
    using S = Sets<>;
    SetFPS<> a(k); for (auto &x : a) std::cin >> x;
    SetFPS<> b(k); for (auto &x : b) std::cin >> x;
    auto cover = S::convolve(a.coeffs(), b.coeffs(), S::OR);
    auto disjoint = a*b;
    std::cout << cover.back() << ' ' << disjoint[a.size()-1] << '\n';
}
