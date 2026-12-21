#ifndef CPG_TREE_AUXILIARY_TREE_HPP
#define CPG_TREE_AUXILIARY_TREE_HPP
// 参考并致谢 hitonanode/cplib-cpp/tree/auxiliary_tree.hpp
#include <unordered_set>
#include <vector>

#ifndef CPG_DATA_STRUCTURE_FAST_SET_HPP
#define CPG_DATA_STRUCTURE_FAST_SET_HPP
// 参考并致谢 hitonanode/cplib-cpp/data_structure/fast_set.hpp
#include <cassert>
#include <cstdint>
#include <vector>

// 动态虚树 · 动态维护
// 增删关键点，同时维护必要的 LCA 和父子关系。
// 顶点从 0 开始编号。
namespace cp {
class TreeFastSet {
    static constexpr int B = 64;

    int n;
    int cnt;
    std::vector<std::vector<uint64_t>> _d;

    static int bsf(uint64_t x) { return __builtin_ctzll(x); }
    static int bsr(uint64_t x) { return 63 - __builtin_clzll(x); }

  public:
    // 维护值域为 [0,n_) 的有序整数集合。
    TreeFastSet(int n_) : n(n_), cnt(0) {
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

    // 返回不小于 i 的最小值，不存在时返回 default_val。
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

    // 返回不大于 i 的最大值，不存在时返回 default_val。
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

    // 返回最小元素，空集返回 n。
    int min() const { return next(0); }
    // 返回最大元素，空集返回 -1。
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
}
#endif

#ifndef CPG_SPARSE_TABLE_RMQ_SPARSE_TABLE_HPP
#define CPG_SPARSE_TABLE_RMQ_SPARSE_TABLE_HPP
// 参考并致谢 hitonanode/cplib-cpp/sparse_table/rmq_sparse_table.hpp
#include <algorithm>
#include <cassert>
#include <vector>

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
    T get(int l, int r) const {
        assert(l >= 0 and r <= N);
        if (l >= r) return defaultT;
        int d = lgx_table[r - l];
        return func(data[d][l], data[d][r - (1 << d)]);
    }
};
}
#endif

// 参考 https://noshi91.github.io/algorithm-encyclopedia/auxiliary-tree
namespace cp {
class AuxiliaryTree {

    int n_ = 0;
    int root_ = -1;

    std::vector<int> v2t; // v2t[v] = t
    std::vector<int> t2v; // t2v[t] = v

    std::vector<int> _rmq_pos;
    StaticRMQ<std::pair<int, int>> _rmq;

    int _auxiliary_root = -1;
    TreeFastSet _is_active;
    TreeFastSet _is_semiactive;
    std::vector<int> _parent;
    std::vector<std::unordered_set<int>> _child;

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

    AuxiliaryTree() = delete;

    AuxiliaryTree(const std::vector<std::vector<int>> &to, int root)
        : n_(to.size()), root_(root), v2t(n_, -1), _rmq_pos(n_, -1), _is_active(n_),
          _is_semiactive(n_), _parent(n_, -1), _child(n_) {
        std::vector<std::pair<int, int>> dfspath;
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
        *this = AuxiliaryTree(to, root);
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

        } else if (_auxiliary_root == -1) {

            _auxiliary_root = t;

        } else if (const int next_root = _get_lca(_auxiliary_root, t);
                   next_root != _auxiliary_root) {

            if (next_root != t) {
                _is_semiactive.insert(next_root);
                _add_edge(next_root, t);
            }
            _add_edge(next_root, _auxiliary_root);
            _auxiliary_root = next_root;

        } else if (const int tnxt = _is_semiactive.next(t, n_);
                   tnxt < n_ and _get_lca(t, tnxt) == t) {

            const int tpar = _parent.at(tnxt);
            assert(tpar >= 0);

            _erase_edge(tpar, tnxt);
            _add_edge(tpar, t);
            _add_edge(t, tnxt);

        } else {

            const int tprv = _is_semiactive.prev(t, -1);
            assert(tprv >= 0);
            const int tprvlca = _get_lca(t, tprv), tnxtlca = tnxt < n_ ? _get_lca(t, tnxt) : n_;

            const int t2 = (tnxt == n_ or _get_lca(tprvlca, tnxtlca) == tnxtlca) ? tprv : tnxt;
            const int tlca = _get_lca(t, t2);

            if (!_is_semiactive.contains(tlca)) {
                const int tc = _is_semiactive.next(tlca, n_);
                const int tpar = _parent.at(tc);
                assert(tpar >= 0);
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

        } else if (num_children == 1) {

            const int tchild = *_child.at(t).begin();

            if (_parent.at(t) == -1) {

                _auxiliary_root = tchild;
                _erase_edge(t, tchild);

            } else {

                const int tpar = _parent.at(t);
                _erase_edge(tpar, t);
                _erase_edge(t, tchild);
                _add_edge(tpar, tchild);
            }

            _is_semiactive.erase(t);

        } else if (num_children == 0 and _parent.at(t) == -1) {

            _auxiliary_root = -1;
            _is_semiactive.erase(t);

        } else {

            assert(num_children == 0 and _parent.at(t) != -1);

            const int tpar = _parent.at(t);
            const int tparpar = _parent.at(tpar);

            if (!_is_active.contains(tpar) and _child.at(tpar).size() == 2) {

                const int t2 =
                    t ^ (*_child.at(tpar).begin()) ^ (*std::next(_child.at(tpar).begin()));
                if (tparpar == -1) {
                    _auxiliary_root = t2;
                    _is_semiactive.erase(tpar);
                    _erase_edge(tpar, t2);
                } else {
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
}
#endif
