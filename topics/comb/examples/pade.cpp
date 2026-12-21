#include "recurrence.hpp"

int main() {
    int d;
    long long n;
    std::cin >> d >> n;
    cp::Poly terms(2*d); for (auto &x : terms) std::cin >> x;
    auto fit = terms.pade();
    if(!fit) std::cout << "NO\n";
    else std::cout << cp::Recurrence<>::coeff(fit->first,fit->second,n) << '\n';
}
