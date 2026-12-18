#include "coefficients.hpp"
using namespace comb;

int main() {
    int n, k;
    std::cin >> n >> k;
    Poly weights(k+1, 1);
    std::cout << Coefficients<>::increasing_runs(weights, n)[n] << std::endl;
}
