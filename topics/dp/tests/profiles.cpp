#include "and_segments.hpp"
#include "digit_dp.hpp"
#include "digit_permutations.hpp"
#include "domino.hpp"
#include "grid_paths.hpp"
#include "keyboard_layout.hpp"
#include "lcis.hpp"
#include "lcs_distribution.hpp"
#include "open_groups.hpp"
#include "palindrome_paths.hpp"
#include "plug_cycle.hpp"
#include "permanent.hpp"
#include "partition.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;

int main() {
    assert(cp::grid_cycles<int>({string(2000,'.'),string(2000,'.')})==1);
    assert(cp::domino_tilings<int>({string(2000,'.')})==1);
    assert(cp::domino_tilings<int>({""})==1);
    assert(cp::grid_hamilton_paths<int>({string(2000,'.')},{0,0},{0,1999})==1);
    assert(cp::grid_hamilton_paths<int>({"..."},{0,0},{1,0})==0);
    assert(cp::grid_hamilton_paths<int>({"#.."},{0,0},{0,2})==0);
    assert(cp::grid_hamilton_paths<int>({"...","..."},{0,0},{1,2})==1);
    assert(cp::grid_hamilton_paths<int>({"....","....","....","...."},{0,0},{0,3})==8);
    assert(cp::permanent_ryser<int>({})==1);

    for (int h = 1; h <= 3; ++h)
        for (int w = 1; w <= 4; ++w) {
            int n = h * w;
            vector<int> adj(n);
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (abs(i / w - j / w) + abs(i % w - j % w) == 1) adj[i] |= 1 << j;
            for (int mask = 0; mask < (1 << n); ++mask) {
                vector<string> a(h, string(w, '#'));
                for (int i = 0; i < n; ++i)
                    if (mask >> i & 1) a[i / w][i % w] = '.';
                auto domino = [&](auto &self, int s) -> int {
                    if (!s) return 1;
                    int i = __builtin_ctz(s), ans = 0;
                    for (int t = adj[i] & s; t; t &= t - 1) ans += self(self, s ^ (1 << i) ^ (t & -t));
                    return ans;
                };
                assert(cp::domino_tilings<int>(a) == domino(domino, mask));
                int start = mask ? __builtin_ctz(mask) : 0;
                auto cycles = [&](auto &self, int i, int s) -> int {
                    if (!s) return adj[i] >> start & 1;
                    int ans = 0;
                    for (int t = adj[i] & s; t; t &= t - 1)
                        ans += self(self, __builtin_ctz(t), s ^ (t & -t));
                    return ans;
                };
                int ans =
                    __builtin_popcount(mask) < 4 ? 0 : cycles(cycles, start, mask ^ (1 << start)) / 2;
                assert(cp::grid_cycles<int>(a) == ans);
                auto paths = [&](auto &self, int i) -> int {
                    if (!(mask >> i & 1)) return 0;
                    if (i == n - 1) return 1;
                    return (i % w + 1 < w ? self(self, i + 1) : 0) + (i + w < n ? self(self, i + w) : 0);
                };
                assert(cp::grid_paths<int>(a) == paths(paths, 0));
            }
        }
    assert(cp::grid_cycles<int>({"....", "....", "....", "...."}) == 6);
    assert(cp::grid_cycles<int>({"..#..", "..#.."}) == 0);
    mt19937 rng(778899);
    auto rnd = [&](int n) { return int(rng() % n); };
    auto word = [&](int n, int k) {
        string s(n, 'a');
        for (auto &c : s) c += rnd(k);
        return s;
    };
    for (int round = 0; round < 500; ++round) {
        int masks = 1 << rnd(9);
        vector<int> costs(masks), chosen_blocks;
        for (auto &v : costs) v = rnd(51) - 25;
        for (int sign : {-1, 1}) {
            auto dp = sign == 1 ? cp::partition_min(costs, &chosen_blocks) : cp::partition_max(costs, &chosen_blocks);
            vector<int> slow(masks, 1000000);
            slow[0] = 0;
            for (int s = 1; s < masks; ++s) {
                for (int t = s; t; t = (t - 1) & s)
                    slow[s] = min(slow[s], sign * costs[t] + slow[s ^ t]);
                assert(dp[s] == sign * slow[s]);
            }
            int used = 0, total = 0;
            for (int block : chosen_blocks) {
                assert(block && !(used & block));
                used |= block;
                total += costs[block];
            }
            assert(used == masks - 1 && total == dp.back());
        }
        int mtx=rnd(10);
        vector<vector<long long>> matrix(mtx,vector<long long>(mtx));
        for(auto &row:matrix) for(auto &v:row) v=rnd(5)-2;
        assert(cp::permanent(matrix)==cp::permanent_ryser(matrix));
        int h = 1 + rnd(5), w = 1 + rnd(6);
        vector<string> a(h);
        for (auto &s : a) s = word(w, 2);
        auto pal = [&](auto &self, int i, int j, string s) -> int {
            s += a[i][j];
            if (i == h - 1 && j == w - 1) return equal(s.begin(), s.end(), s.rbegin());
            return (i + 1 < h ? self(self, i + 1, j, s) : 0) + (j + 1 < w ? self(self, i, j + 1, s) : 0);
        };
        assert(cp::palindrome_paths<int>(a) == pal(pal, 0, 0, ""));

        int l = rnd(500), r = l + rnd(500), d = 1 + rnd(13);
        auto step = [&](int s, int c) { return c == 7 ? -1 : (s * 10 + c) % d; };
        auto f = cp::digit_dp<long long, true>(to_string(l), to_string(r), d, 0, step);
        vector<int> cnt(d), sum(d);
        for (int i = l; i <= r; ++i)
            if (to_string(i).find('7') == string::npos) ++cnt[i % d], sum[i % d] += i;
        for (int i = 0; i < d; ++i) assert(f[i].count == cnt[i] && f[i].sum == sum[i]);

        string digits = word(1 + rnd(7), 4);
        for (auto &c : digits) c += '0' - 'a';
        sort(digits.begin(), digits.end());
        cnt.assign(d, 0);
        do {
            if (digits[0] != '0') ++cnt[stoi(digits) % d];
        } while (next_permutation(digits.begin(), digits.end()));
        assert(cp::digit_permutations<int>(digits, d) == cnt);

        int m = rnd(7), n = rnd(7);
        string x = word(m, 3), y = word(n, 3);
        vector<int> freq(m + 1);
        int longest = 0;
        auto subseq = [](string s, string t) {
            size_t p = 0;
            for (char c : s)
                if (p < t.size() && t[p] == c) ++p;
            return p == t.size();
        };
        for (int t = 0; t < (1 << n); ++t) {
            string target(n, 'a');
            for (int i = 0; i < n; ++i) target[i] += t >> i & 1;
            int best = 0;
            for (int s = 0; s < (1 << m); ++s) {
                string part;
                for (int i = 0; i < m; ++i)
                    if (s >> i & 1) part += x[i];
                if (subseq(target, part)) best = max(best, int(part.size()));
                if (!t && is_sorted(part.begin(), part.end()) &&
                    adjacent_find(part.begin(), part.end()) == part.end() && subseq(y, part))
                    longest = max(longest, int(part.size()));
            }
            ++freq[best];
        }
        assert(cp::lcs_distribution<int>(x, "ab", n) == freq);
        auto z = cp::lcis(vector<char>(x.begin(), x.end()), vector<char>(y.begin(), y.end()));
        assert(int(z.size()) == longest);
        int p = -1, q = -1;
        for (auto [i, j] : z) {
            assert(i > p && j > q && x[i] == y[j] && (p < 0 || x[p] < x[i]));
            p = i;
            q = j;
        }

        n = 1 + rnd(5);
        vector<tuple<int, int, unsigned>> rules;
        int cntRules = rnd(6);
        for (int i = 0; i < cntRules; ++i) {
            l = rnd(n);
            r = l + 1 + rnd(n - l);
            rules.emplace_back(l, r, rnd(4));
        }
        int total = 0;
        for (int s = 0; s < (1 << (2 * n)); ++s) {
            bool ok = true;
            for (auto [u, v, b] : rules) {
                unsigned x = 3;
                for (int i = u; i < v; ++i) x &= s >> (2 * i);
                ok &= x == b;
            }
            total += ok;
        }
        assert(cp::and_segments<int>(n, 2, rules) == total);
        vector<int> a1(rnd(8));
        for (auto &v : a1) v = rnd(9) - 4;
        vector<int> hist(14);
        vector<pair<int, int>> groups(a1.size());
        auto dfs = [&](auto &self, int i, int k) -> void {
            if (i == int(a1.size())) {
                int cost = 0;
                for (int j = 0; j < k; ++j) cost += groups[j].second - groups[j].first;
                if (cost < int(hist.size())) ++hist[cost];
                return;
            }
            for (int j = 0; j <= k; ++j) {
                auto old = groups[j];
                if (j == k)
                    groups[j] = {a1[i], a1[i]};
                else
                    groups[j] = {min(old.first, a1[i]), max(old.second, a1[i])};
                self(self, i + 1, k + (j == k));
                groups[j] = old;
            }
        };
        dfs(dfs, 0, 0);
        assert(cp::group_ranges<int>(a1, 13) == hist);
        m = 1 + rnd(6);
        string text = word(15, m);
        auto [score, layout] = cp::keyboard_layout(text, m);
        auto eval = [&](vector<int> order) {
            vector<int> pos(m);
            for (int j = 0; j < m; ++j) pos[order[j]] = j;
            int sum = 0;
            for (int j = 1; j < int(text.size()); ++j)
                sum += abs(pos[text[j] - 'a'] - pos[text[j - 1] - 'a']);
            return sum;
        };
        assert(eval(layout) == score);
        iota(layout.begin(), layout.end(), 0);
        do {
            assert(eval(layout) >= score);
        } while (next_permutation(layout.begin(), layout.end()));
    }
    auto zero = cp::digit_dp<int>("0", "000", 2, 0, [](int, int d) { return int(!d); });
    assert(zero[1].count == 1 && zero[0].count == 0);
    cout << "Grid masks through 3x4 and 500 counting rounds passed\n";
}
