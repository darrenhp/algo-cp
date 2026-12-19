// Compare plug states with independent path enumeration. With no time argument,
// traverse every obstacle mask up to 3x4 and all prescribed endpoint pairs.
#include "domino.hpp"
#include "permanent.hpp"
#include "plug_cycle.hpp"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <iostream>
#include <numeric>
#include <random>
using namespace std;
using Grid = vector<string>;
using T = long long;
using Point = pair<int, int>;
using Mask = unsigned long long;
static int bit(Mask m) { return __builtin_ctzll(m); }
static int sizeOf(Mask m) { return __builtin_popcountll(m); }

void check(int h, int w, Mask mask, int step) {
    Grid board(h, string(w, '#'));
    auto pos = [&](int i) { return Point{i / w, i % w}; };
    vector<Mask> adj(h * w);
    for (int i = 0; i < h * w; ++i) {
        if ((mask >> i) & 1)
            board[i / w][i % w] = '.';
        for (int j = 0; j < h * w; ++j)
            if (abs(i / w - j / w) + abs(i % w - j % w) == 1)
                adj[i] |= 1ULL << j;
    }
    auto cover = [&](auto &self, Mask left) -> T {
        if (!left)
            return 1;
        int u = bit(left);
        T sum = 0;
        for (Mask t = adj[u] & left; t; t &= t - 1)
            sum += self(self, left ^ (1ULL << u) ^ (t & -t));
        return sum;
    };
    assert(cp::domino_tilings<T>(board) == cover(cover, mask));
    if (!mask) {
        assert(cp::grid_cycles<T>(board) == 0);
        return;
    }
    for (Mask sources = mask; sources; sources &= sources - 1) {
        int u = bit(sources);
        vector<T> paths(h * w);
        auto dfs = [&](auto &self, int x, Mask rest) -> void {
            if (!rest) {
                ++paths[x];
                return;
            }
            for (Mask t = adj[x] & rest; t; t &= t - 1)
                self(self, bit(t), rest ^ (t & -t));
        };
        dfs(dfs, u, mask ^ (1ULL << u));
        if (sources == mask) {
            T c = 0;
            if (sizeOf(mask) >= 4)
                for (Mask t = adj[u]; t; t &= t - 1)
                    c += paths[bit(t)];
            assert(c == 2 * cp::grid_cycles<T>(board));
        }
        for (Mask targets = sources; targets; targets &= targets - 1) {
            int v = bit(targets);
            auto start = pos(u), goal = pos(v);
            if (step & 1)
                swap(start, goal);
            T got = cp::grid_hamilton_paths<T>(board, start, goal);
            if (got != paths[v]) {
                cerr << "mask " << mask << " grid " << h << "x" << w << " ends " << u << " " << v
                     << " expected " << paths[v] << " got " << got << endl;
                abort();
            }
        }
    }
}
int main(int argc, char **argv) {
    if (argc < 3) {
        for (int h = 1; h <= 3; ++h)
            for (int w = 1; w <= 4; ++w)
                for (int s = 0; s < 1 << (h * w); ++s)
                    check(h, w, s, s);
        cout << "Prescribed endpoints through 3x4 passed" << endl;
        return 0;
    }
    using namespace chrono;
    auto seed = stoull(argv[1]);
    auto start = steady_clock::now(), report = start, end = start + seconds(stoi(argv[2]));
    do {
        if (steady_clock::now() >= report) {
            cout << duration_cast<seconds>(steady_clock::now() - start).count() << "s seed " << seed
                 << endl;
            report += minutes(5);
        }
        // Cover every 4x5 obstacle mask once, then target denser connected boards.
        if (seed < (1ULL<<20)) {
            check(4,5,seed,seed&1);
            if (++seed == (1ULL<<20)) cout << "All 4x5 masks passed" << endl;
            continue;
        }
        mt19937_64 rng(seed);
        int h = 3 + rng() % 4, w = 5 + rng() % 5;
        if (rng() & 1)
            swap(h, w);
        int n = h * w;
        Mask mask = 1ULL << (rng() % n);
        int bound = 14 + rng() % (min(n, 24) - 13);
        // Grow a connected region, with occasional disconnections.
        for (int t = 0; t < 200 && sizeOf(mask) < bound; ++t) {
            int i = rng() % n;
            if ((i >= w && (mask >> (i - w) & 1)) || (i + w < n && (mask >> (i + w) & 1)) ||
                (i % w && (mask >> (i - 1) & 1)) || (i % w + 1 < w && (mask >> (i + 1) & 1)) ||
                !(rng() % 100))
                mask |= 1ULL << i;
        }
        check(h, w, mask, seed & 1);
        int m = rng() % 12;
        vector<vector<T>> a(m, vector<T>(m));
        for (auto &row : a)
            for (auto &v : row)
                v = int(rng() % 5) - 2;
        assert(cp::permanent(a) == cp::permanent_ryser(a));
        ++seed;
    } while (steady_clock::now() < end);
    cout << "passed through seed " << seed - 1 << endl;
}
