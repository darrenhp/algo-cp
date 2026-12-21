#include "../../../include/comb/dp.hpp"
#include "../../../include/comb/counting.hpp"
#include <random>
#include <numeric>
#include <climits>
using namespace cp;

int main() {
    std::mt19937 gen(125);
    for (int round = 0; round < 500; ++round) {
        int n = gen()%8, offset = 0;
        std::vector<int> lo(n), hi(n), cap(n);
        for (int i = 0; i < n; ++i) {
            offset += lo[i] = int(gen()%11)-5;
            hi[i] = lo[i]+(cap[i] = gen()%5);
        }
        for (int s = -1; s <= 29; ++s)
            assert(DP<>::ranges(s+offset,lo,hi) == Counting<>::ranges(s,std::vector<int>(n),cap));
    }
    assert(DP<>::ranges(2,{4},{2}) == 0);
    assert(DP<>::ranges(INT_MAX-1,{INT_MIN,0},{INT_MAX,1}) == 2);
    assert(DP<ModInt<8>>::ranges(3,{0,0,0},{2,2,2}) == 7);
    assert(Counting<>::ranges_large(LLONG_MAX,{LLONG_MAX,LLONG_MAX}) == mint(LLONG_MAX)+1);
    for (int n = 1; n <= 8; ++n) {
        int total = n*(n-1)/2;
        std::vector<int> p(n);
        std::iota(p.begin(),p.end(),0);
        std::vector<mint> inv(total+3);
        std::map<std::string,int> counts;
        do {
            int k = 0;
            std::string signs;
            for (int i = 1; i < n; ++i) {
                signs += p[i-1] < p[i] ? '<' : '>';
                for (int j = 0; j < i; ++j) k += p[j] > p[i];
            }
            ++counts[signs];
            inv[k] += 1;
        } while (std::next_permutation(p.begin(),p.end()));
        assert(DP<>::inversions(n,total+2)==inv);
        for (int k = 0; k <= total+2; ++k) assert(DP<>::inversion_count(n,k)==inv[k]);
        for (auto &[signs,count] : counts) assert(DP<>::inequalities(signs)==count);
    }
    assert(DP<>::inversion_count(100000,4999949999LL)==99999);
    assert(DP<>::inversion_count(0,-1)==0);
}
