#include "../../../include/comb/evaluation.hpp"
#include "../../../include/comb/trees.hpp"
#include "../../../include/comb/sequences.hpp"
#include "../../../include/comb/sets.hpp"
#include "../../../include/comb/min25.hpp"
#include "../../../include/comb/arithmetic.hpp"
#include "../../../include/comb/dp.hpp"
#include "../../../include/comb/series.hpp"
#include "../../../include/comb/composition.hpp"
#include "../../../include/comb/prime_power.hpp"
#include <string>

using namespace cp;
Poly read(int n) {
    Poly a(n);
    for (auto &x : a) std::cin >> x;
    return a;
}
int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc != 2) return 1;
    std::string task = argv[1];
    if (task == "binomial_coefficient") {
        int tests, modulus;
        std::cin >> tests >> modulus;
        BinomialMod table(modulus);
        while (tests--) {
            long long n, k;
            std::cin >> n >> k;
            std::cout << table.C(n,k) << '\n';
        }
        return 0;
    }
    if (task == "sum_of_multiplicative_function") {
        int tests;
        std::cin >> tests;
        using M = ModInt<469762049>;
        while (tests--) {
            long long n;
            M a, b;
            std::cin >> n >> a >> b;
            std::cout << Min25<M>(n).sum(a,b,[=](long long p,int e,long long) {
                return a*e+b*p;
            }) << '\n';
        }
        return 0;
    }
    if (task == "sum_of_totient_function" || task == "counting_primes") {
        long long n;
        std::cin >> n;
        if (task == "sum_of_totient_function") std::cout << Min25<>(n).totient();
        else std::cout << Arithmetic::prime_count(n);
        std::cout << '\n';
        return 0;
    }
    int n, m;
    std::cin >> n;
    using SF = SetFPS<>;
    Poly a;
    if (task == "convolution_mod_1000000007") {
        std::cin >> m;
        using F = FPS<ModInt<1000000007>>;
        F f(n), g(m);
        for (auto &x : f) std::cin >> x;
        for (auto &x : g) std::cin >> x;
        auto c = f*g;
        for (int i = 0; i < c.len(); ++i) std::cout << c[i] << (i+1 == c.len() ? '\n' : ' ');
        return 0;
    }
    if(task == "multipoint_evaluation") {
        std::cin >> m;
        auto f = read(n);
        a = f.eval(read(m));
    } else if(task == "polynomial_interpolation") {
        auto xs = read(n);
        a = Poly::interpolate(xs,read(n));
    } else if(task == "multipoint_evaluation_on_geometric_sequence") {
        mint x, q;
        std::cin >> m >> x >> q;
        a = Evaluation<>::geometric(read(n),x,q,m);
    } else if(task == "characteristic_polynomial") {
        Trees<>::Matrix x(n,std::vector<mint>(n)), identity = x;
        for (int i = 0; i < n; ++i) {
            identity[i][i] = 1;
            for (auto &v : x[i]) { std::cin >> v; v = -v; }
        }
        a = Trees<>::pencil(std::move(x),std::move(identity));
    } else if (task == "subset_convolution") {
        auto x = SF::from_coeffs(read(1<<n));
        a = (x*SF::from_coeffs(read(1<<n))).coeffs();
    } else if (task == "exp_of_set_power_series") a = SF::from_coeffs(read(1<<n)).exp().coeffs();
    else if (task == "log_of_set_power_series") a = SF::from_coeffs(read(1<<n)).log().coeffs();
    else if (task == "polynomial_composite_set_power_series") {
        std::cin >> m;
        auto f = read(n);
        a = SF::from_coeffs(read(1<<m)).compose(f).coeffs();
    } else if (task == "power_projection_of_set_power_series") {
        std::cin >> m;
        auto s = read(1<<n);
        a = SF::from_coeffs(std::move(s)).project(read(1<<n),m);
    } else if (task == "sharp_p_subset_sum" || task == "number_of_subsequences") {
        if (task == "sharp_p_subset_sum") std::cin >> m;
        std::vector<int> v(n);
        for (int &x : v) std::cin >> x;
        if (task == "number_of_subsequences") a = {DP<>::distinct(v)};
        else {
            a = Sequences<>::subset_sum(v,m);
            a.erase(a.begin());
        }
    } else if (task == "gcd_convolution" || task == "lcm_convolution") {
        auto x = read(n), y = read(n);
        x.insert(x.begin(),0);
        y.insert(y.begin(),0);
        a = Arithmetic::lattice<mint>(x,y,task=="gcd_convolution");
        a.erase(a.begin());
    } else if (task == "composition_of_formal_power_series") {
        auto f = read(n);
        a = Composition<>::compose(f,read(n),n);
    } else if (task == "compositional_inverse_of_formal_power_series") {
        a = Composition<>::revert(read(n),n);
    } else if (task == "bernoulli_number") a = Series<>::bernoulli(n);
    else if (task == "bell_number") a = Sequences<>::bell(n);
    else if (task == "partition_function") a = Sequences<>::partitions(n);
    else if (task == "stirling_number_of_the_second_kind") a = Sequences<>::stirling2(n);
    else if (task == "inv_of_formal_power_series") a = read(n).inv(n);
    else if (task == "convolution_mod") {
        std::cin >> m;
        a = read(n);
        a = a * read(m);
    } else if (task == "bitwise_and_convolution" || task == "bitwise_xor_convolution") {
        a = read(1 << n);
        a = Sets<>::convolve(a,read(1 << n),task == "bitwise_and_convolution" ? Sets<>::AND : Sets<>::XOR);
    } else return 1;
    for (int i = 0; i < a.len(); ++i) std::cout << a[i] << (i+1 == a.len() ? '\n' : ' ');
}
