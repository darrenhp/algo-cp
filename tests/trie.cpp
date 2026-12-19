#include "tests/seed.hpp"
#include "snippets/binary_trie.hpp"
#include "snippets/persistent_trie.hpp"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

template <int B, class U> void check(unsigned seed) {
    std::mt19937_64 rng(seed);
    constexpr U mask = std::numeric_limits<U>::max() >> (std::numeric_limits<U>::digits - B);
    std::vector<U> a{0, mask, mask, 1, 0, U(mask / 2 + 1)};
    cp::PersistentTrie<B> h;
    for (int i = 0; i < 90; ++i)
        a.push_back(U(rng()) & mask);
    for (U x : a)
        h.push(x);
    for (int i = 0; i < 200; ++i) {
        int l = rng() % (a.size() + 1), r = rng() % (a.size() + 1);
        if (l > r) std::swap(l, r);
        if (!i) {
            l = 0;
            r = a.size();
        }
        cp::BinaryTrie<U> t(B);
        U x = U(rng()) & mask;
        std::vector<U> v;
        for (int j = l; j < r; ++j) {
            t.insert(a[j]);
            v.push_back(x ^ a[j]);
        }
        std::sort(v.begin(), v.end());
        for (std::uint64_t limit :
             {std::uint64_t(0), std::uint64_t(x), std::uint64_t(mask), UINT64_MAX}) {
            int cnt = std::lower_bound(v.begin(), v.end(), limit) - v.begin();
            assert(t.count_less_xor(x, limit) == cnt);
            assert(h.count_less_xor(l, r, x, limit) == cnt);
        }
        if (v.empty()) continue;
        int k = rng() % v.size();
        assert(h.kth_xor(l, r, x, k) == v[k] && t.kth_xor(x, k) == v[k]);
        assert(h.min_xor(l, r, x) == v.front() && t.min_xor(x) == v.front());
        assert(h.max_xor(l, r, x) == v.back() && t.max_xor(x) == v.back());
        t.erase(a[l]);
        assert(!t.contains(a[l]));
    }
}
int main() {
    auto seed = test_seed(1107);
    check<1, std::uint32_t>(seed);
    check<31, std::uint32_t>(seed);
    check<32, std::uint32_t>(seed);
    check<33, std::uint64_t>(seed);
    check<64, std::uint64_t>(seed);
    cp::BinaryTrie<int> t;
    t.insert(std::numeric_limits<int>::max());
    assert(t.count_less_xor(0, -1) == 0);
    assert(t.count_less_xor(0, 1ULL << 31) == 1);
}
