#ifndef CPG_TREE_AUXILIARY_TREE_HPP
#define CPG_TREE_AUXILIARY_TREE_HPP
// hitonanode/cplib-cpp/tree/auxiliary_tree.hpp
#include <unordered_set>
#include <vector>

#ifndef CPG_DATA_STRUCTURE_FAST_SET_HPP
#define CPG_DATA_STRUCTURE_FAST_SET_HPP
// hitonanode/cplib-cpp/data_structure/fast_set.hpp
#include <cassert>
#include <cstdint>
#include <vector>

// Sorted set of integers [0, n)
// Space complexity: (64 / 63) n + O(log n) bit
namespace cp {
class fast_set {
    static constexpr int B = 64;

    int n;
    int cnt;
    std::vector<std::vector<uint64_t>> _d;

    static int bsf(uint64_t x) { return __builtin_ctzll(x); }
    static int bsr(uint64_t x) { return 63 - __builtin_clzll(x); }

  public:
    // 0 以上 n_ 未満の整数が入れられる sorted set を作成
    fast_set(int n_) : n(n_), cnt(0) {
        do {
            n_ = (n_ + B - 1) / B;
            _d.push_back(std::vector<uint64_t>(n_));
        } while (n_ > 1);
    }

    bool contains(int i) const {
        assert(0 <= i and i < n);
        return (_d.front().at(i / B) >> (i % B)) & 1;
    }

    void insert(int i) {
        assert(0 <= i and i < n);
        if (contains(i)) return;
        ++cnt;
        for (auto &vec : _d) {
            bool f = vec.at(i / B);
            vec.at(i / B) |= 1ULL << (i % B);
            i /= B;
            if (f) break;
        }
    }

    void erase(int i) {
        assert(0 <= i and i < n);
        if (!contains(i)) return;
        --cnt;
        for (auto &vec : _d) {
            vec.at(i / B) &= ~(1ULL << (i % B));
            i /= B;
            if (vec.at(i)) break;
        }
    }

    // i 以上の最小要素 なければ default_val
    int next(int i, const int default_val) const {
        assert(0 <= i and i <= n);

        for (auto itr = _d.cbegin(); itr != _d.cend(); ++itr, i = i / B + 1) {
            if (i / B >= int(itr->size())) break;

            if (auto d = itr->at(i / B) >> (i % B); d) {
                i += bsf(d);
                while (itr != _d.cbegin()) i = i * B + bsf((--itr)->at(i));
                return i;
            }
        }

        return default_val;
    }
    int next(const int i) const { return next(i, n); }

    // i 以下の最小要素 なければ default_val
    int prev(int i, int default_val = -1) const {
        assert(-1 <= i and i < n);

        for (auto itr = _d.cbegin(); itr != _d.cend() and i >= 0; ++itr, i = i / B - 1) {
            if (auto d = itr->at(i / B) << (B - 1 - i % B); d) {
                i += bsr(d) - (B - 1);
                while (itr != _d.cbegin()) i = i * B + bsr((--itr)->at(i));
                return i;
            }
        }

        return default_val;
    }

    // return minimum element (if exists) or `n` (empty)
    int min() const { return next(0); }
    // return maximum element (if exists) or `-1` (empty)
    int max() const { return prev(n - 1); }
    int size() const { return cnt; }
    bool empty() const { return cnt == 0; }

    void clear() {
        if (!cnt) return;
        cnt = 0;
        auto rec = [&](auto &&self, int d, int x) -> void {
            if (d) {
                for (auto m = _d.at(d).at(x); m;) {
                    int i = bsf(m);
                    m -= 1ULL << i;
                    self(self, d - 1, x * B + i);
                }
            }
            _d.at(d).at(x) = 0;
        };
        rec(rec, _d.size() - 1, 0);
    }
};
} // namespace cp
#endif

#ifndef CPG_SPARSE_TABLE_RMQ_SPARSE_TABLE_HPP
#define CPG_SPARSE_TABLE_RMQ_SPARSE_TABLE_HPP
// hitonanode/cplib-cpp/sparse_table/rmq_sparse_table.hpp
#include <algorithm>
#include <cassert>
#include <vector>

// CUT begin
// Range Minimum Query for static sequence by sparse table
// Complexity: $O(N \log N)$ for precalculation, $O(1)$ per query
namespace cp {
template <typename T> struct StaticRMQ {
    inline T func(const T &l, const T &r) const noexcept { return std::min<T>(l, r); }
    int N, lgN;
    T defaultT;
    std::vector<std::vector<T>> data;
    std::vector<int> lgx_table;
    StaticRMQ() = default;
    StaticRMQ(const std::vector<T> &sequence, T defaultT) : N(sequence.size()), defaultT(defaultT) {
        lgx_table.resize(N + 1);
        for (int i = 2; i < N + 1; i++) lgx_table[i] = lgx_table[i >> 1] + 1;
        lgN = lgx_table[N] + 1;
        data.assign(lgN, std::vector<T>(N, defaultT));
        data[0] = sequence;
        for (int d = 1; d < lgN; d++) {
            for (int i = 0; i + (1 << d) <= N; i++) {
                data[d][i] = func(data[d - 1][i], data[d - 1][i + (1 << (d - 1))]);
            }
        }
    }
    T get(int l, int r) const { // [l, r), 0-indexed
        assert(l >= 0 and r <= N);
        if (l >= r) return defaultT;
        int d = lgx_table[r - l];
        return func(data[d][l], data[d][r - (1 << d)]);
    }
};
} // namespace cp
#endif

// Data structure maintaining "compressed graph" of subsets of the vertices of a tree
// Known as "auxiliary tree" and "virtual tree"
// https://noshi91.github.io/algorithm-encyclopedia/auxiliary-tree
namespace cp {
class auxiliary_tree {

    int n_ = 0;
    int root_ = -1;

    // Each node is labeled by both v (given as input) and t (DFS preorder)
    std::vector<int> v2t; // v2t[v] = t
    std::vector<int> t2v; // t2v[t] = v

    // To get LCA of two vertices in O(1) per query
    std::vector<int> _rmq_pos;
    StaticRMQ<std::pair<int, int>> _rmq;

    // Auxiliary tree info
    // Variables starting with '_' are labeled by t, not v
    int _auxiliary_root = -1; // LCA of all currently activated vertices
    fast_set _is_active;      // "t in _is_active" iff t is activated
    fast_set _is_semiactive;  // "t in _is_semiactive" iff t is used in the current tree
    std::vector<int> _parent; // _parent[t] = parent of t in the current tree
    std::vector<std::unordered_set<int>> _child; // _child[t] = children of t in the current tree

    int _get_lca(int t1, int t2) const {
        if (t1 > t2) std::swap(t1, t2);
        return _rmq.get(_rmq_pos.at(t1), _rmq_pos.at(t2) + 1).second;
    }

    void _add_edge(int tpar, int tchild) {
        assert(tpar != tchild);
        assert(_parent.at(tchild) == -1);

        _parent.at(tchild) = tpar;
        _child.at(tpar).insert(tchild);
    }

    void _erase_edge(int tpar, int tchild) {
        assert(tpar != tchild);
        assert(_parent.at(tchild) == tpar);

        _parent.at(tchild) = -1;
        _child.at(tpar).erase(tchild);
    }

  public:
    int n() const { return n_; }

    int original_root() const { return root_; }

    int auxiliary_root() const { return _auxiliary_root == -1 ? -1 : t2v.at(_auxiliary_root); }

    bool is_active(int v) const { return _is_active.contains(v2t.at(v)); }

    bool is_semiactive(int v) const { return _is_semiactive.contains(v2t.at(v)); }

    int get_parent(int v) const {
        const int t = v2t.at(v);
        return _parent.at(t) == -1 ? -1 : t2v.at(_parent.at(t));
    }

    std::vector<int> get_children(int v) const {
        const int t = v2t.at(v);
        std::vector<int> ret;
        ret.reserve(_child.at(t).size());
        for (int c : _child.at(t)) ret.push_back(t2v.at(c));
        return ret;
    }

    auxiliary_tree() = delete;

    auxiliary_tree(const std::vector<std::vector<int>> &to, int root)
        : n_(to.size()), root_(root), v2t(n_, -1), _rmq_pos(n_, -1), _is_active(n_),
          _is_semiactive(n_), _parent(n_, -1), _child(n_) {
        std::vector<std::pair<int, int>> dfspath; // (depth, t[v])
        t2v.reserve(n_);

        assert(0 <= root && root < n_);
        std::vector<int> stack{root}, cursor(n_);
        dfspath.reserve(2 * n_ - 1);
        while (!stack.empty()) {
            int u = stack.back(), depth = int(stack.size()) - 1;
            if (v2t[u] < 0) {
                v2t[u] = t2v.size();
                t2v.push_back(u);
                _rmq_pos[v2t[u]] = dfspath.size();
            }
            dfspath.emplace_back(depth, v2t[u]);
            int &i = cursor[u];
            while (i < (int)to[u].size() && v2t[to[u][i]] >= 0) i++;
            if (i == (int)to[u].size())
                stack.pop_back();
            else
                stack.push_back(to[u][i++]);
        }
        assert((int)t2v.size() == n_);
        _rmq = {dfspath, std::make_pair(n_, -1)};
    }

    void reset(const std::vector<std::vector<int>> &to, int root = 0) {
        *this = auxiliary_tree(to, root);
    }
    void clear() {
        _auxiliary_root = -1;
        _is_active.clear();
        _is_semiactive.clear();
        for (int i = 0; i < n_; i++) {
            _parent[i] = -1;
            _child[i].clear();
        }
    }
    void activate(int v_) {
        const int t = v2t.at(v_);

        if (_is_semiactive.contains(t)) {

            // Already semiactive. Nothing to do.

        } else if (_auxiliary_root == -1) {

            // Add one vertex to empty set.
            _auxiliary_root = t;

        } else if (const int next_root = _get_lca(_auxiliary_root, t);
                   next_root != _auxiliary_root) {

            // New node is outside the current tree. Update root.
            if (next_root != t) {
                _is_semiactive.insert(next_root);
                _add_edge(next_root, t);
            }
            _add_edge(next_root, _auxiliary_root);
            _auxiliary_root = next_root;

        } else if (const int tnxt = _is_semiactive.next(t, n_);
                   tnxt < n_ and _get_lca(t, tnxt) == t) {

            // New node lies on the path of the current tree. Insert new node.
            const int tpar = _parent.at(tnxt);
            assert(tpar >= 0);

            // tpar->tnxt => tpar->t->tnxt
            _erase_edge(tpar, tnxt);
            _add_edge(tpar, t);
            _add_edge(t, tnxt);

        } else {

            // New node is "under" the current tree.
            const int tprv = _is_semiactive.prev(t, -1);
            assert(tprv >= 0);
            const int tprvlca = _get_lca(t, tprv), tnxtlca = tnxt < n_ ? _get_lca(t, tnxt) : n_;

            const int t2 = (tnxt == n_ or _get_lca(tprvlca, tnxtlca) == tnxtlca) ? tprv : tnxt;
            const int tlca = _get_lca(t, t2);

            if (!_is_semiactive.contains(tlca)) {
                const int tc = _is_semiactive.next(tlca, n_);
                const int tpar = _parent.at(tc);
                assert(tpar >= 0);
                // tpar->tc => tpar->tlca->tc
                _is_semiactive.insert(tlca);
                _erase_edge(tpar, tc);
                _add_edge(tpar, tlca);
                _add_edge(tlca, tc);
            }

            _add_edge(tlca, t);
        }

        _is_semiactive.insert(t);
        _is_active.insert(t);
    }

    void deactivate(int v_) {
        const int t = v2t.at(v_);

        if (!_is_active.contains(t)) return;

        const int num_children = _child.at(t).size();

        if (num_children > 1) { // (1)

            // Nothing to do (just deactivate it). Still semiactivated.

        } else if (num_children == 1) {

            // Delete this vertex from the current tree.
            const int tchild = *_child.at(t).begin();

            if (_parent.at(t) == -1) {

                // Root changes.
                // t->tchild => tchild
                _auxiliary_root = tchild;
                _erase_edge(t, tchild);

            } else {

                // tpar->t->tchild => tpar->tchild
                const int tpar = _parent.at(t);
                _erase_edge(tpar, t);
                _erase_edge(t, tchild);
                _add_edge(tpar, tchild);
            }

            _is_semiactive.erase(t);

        } else if (num_children == 0 and _parent.at(t) == -1) {

            // Erase the only vertex in the current tree.
            _auxiliary_root = -1;
            _is_semiactive.erase(t);

        } else {

            assert(num_children == 0 and _parent.at(t) != -1);

            const int tpar = _parent.at(t);
            const int tparpar = _parent.at(tpar);

            if (!_is_active.contains(tpar) and _child.at(tpar).size() == 2) {

                // In only this case, parent of t is also erased.
                const int t2 =
                    t ^ (*_child.at(tpar).begin()) ^ (*std::next(_child.at(tpar).begin()));
                if (tparpar == -1) {
                    // t<-tpar->t2 => t2
                    _auxiliary_root = t2;
                    _is_semiactive.erase(tpar);
                    _erase_edge(tpar, t2);
                } else {
                    // tparpar->tpar->t2 => tparpar->t2
                    _is_semiactive.erase(tpar);
                    _erase_edge(tparpar, tpar);
                    _erase_edge(tpar, t2);
                    _add_edge(tparpar, t2);
                }
            }
            _erase_edge(tpar, t);
            _is_semiactive.erase(t);
        }

        _is_active.erase(t);
    }
};
using AuxiliaryTree = auxiliary_tree;
} // namespace cp
#endif

/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
