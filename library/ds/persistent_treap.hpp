

#include <cassert>
#include <cstdint>
#include <deque>
#include <functional>
#include <optional>
#include <random>
#include <type_traits>
#include <utility>
#include <vector>

// CUT begin
namespace cp {
namespace detail {
// 两种有序树只在写入时区别对待节点。持久化时只复制发生变化的路径。
template <class T, class Compare, bool Persistent> class OrderedTree {
    struct Node {
        T x;
        std::uint32_t priority;
        int l = -1, r = -1, cnt = 1, size = 1;
    };
    std::conditional_t<Persistent, std::deque<Node>, std::vector<Node>> pool;
    int free_head = -1;
    std::mt19937_64 rng;
    [[no_unique_address]] Compare less;
    int create(const T &x) {
        if constexpr (!Persistent) {
            if (free_head >= 0) {
                int p = free_head;
                free_head = pool[p].l;
                pool[p] = Node{x, std::uint32_t(rng())};
                return p;
            }
        }
        pool.push_back({x, std::uint32_t(rng())});
        return int(pool.size()) - 1;
    }
    int writable(int p) {
        if constexpr (!Persistent) return p;
        pool.push_back(pool[p]);
        return int(pool.size()) - 1;
    }
    int pull(int p) {
        auto &u = pool[p];
        u.size = u.cnt + size(u.l) + size(u.r);
        return p;
    }
    int join(int a, int b) {
        if (a < 0) return b;
        if (b < 0) return a;
        if (pool[a].priority > pool[b].priority) {
            a = writable(a);
            pool[a].r = join(pool[a].r, b);
            return pull(a);
        }
        b = writable(b);
        pool[b].l = join(a, pool[b].l);
        return pull(b);
    }

  public:
    explicit OrderedTree(std::uint64_t seed, Compare cmp) : rng(seed), less(std::move(cmp)) {}
    int nodes() const { return int(pool.size()); }
    int size(int p) const { return p < 0 ? 0 : pool[p].size; }
    int change(int p, const T &x, int delta) {
        if (p < 0) return delta < 0 ? -1 : create(x);
        bool left = less(x, pool[p].x);
        if (!left && !less(pool[p].x, x)) {
            if (delta < 0 && pool[p].cnt == 1) {
                int q = join(pool[p].l, pool[p].r);
                if constexpr (!Persistent) {
                    pool[p].l = free_head;
                    free_head = p;
                }
                return q;
            }
            p = writable(p);
            pool[p].cnt += delta;
            return pull(p);
        }
        // 递归可能扩容，返回前只保存编号。
        int old = left ? pool[p].l : pool[p].r;
        int q = change(old, x, delta);
        if (Persistent && q == old) return p;
        p = writable(p);
        int &link = left ? pool[p].l : pool[p].r;
        link = q;
        if (q < 0 || pool[q].priority <= pool[p].priority) return pull(p);
        // 只有插入的新节点能越过原父节点。此处 q 属于当前编辑，可直接旋转。
        assert(delta > 0);
        int &inner = left ? pool[q].r : pool[q].l;
        link = inner;
        inner = pull(p);
        return pull(q);
    }
    int rank(int p, const T &x, bool upper = false) const {
        int ans = 0;
        while (p >= 0) {
            const auto &u = pool[p];
            if (upper ? !less(x, u.x) : less(u.x, x)) {
                ans += size(u.l) + u.cnt;
                p = u.r;
            } else
                p = u.l;
        }
        return ans;
    }
    int count(int p, const T &x) const {
        while (p >= 0) {
            const auto &u = pool[p];
            if (less(x, u.x))
                p = u.l;
            else if (less(u.x, x))
                p = u.r;
            else
                return u.cnt;
        }
        return 0;
    }
    T kth(int p, int k) const {
        assert(0 <= k && k < size(p));
        for (;;) {
            const auto &u = pool[p];
            int l = size(u.l);
            if (k < l)
                p = u.l;
            else if (k < l + u.cnt)
                return u.x;
            else {
                k -= l + u.cnt;
                p = u.r;
            }
        }
    }
    std::optional<T> bound(int p, const T &x, bool upper) const {
        int ans = -1;
        while (p >= 0) {
            const auto &u = pool[p];
            if (upper ? less(x, u.x) : !less(u.x, x)) {
                ans = p;
                p = u.l;
            } else
                p = u.r;
        }
        if (ans < 0) return std::nullopt;
        return pool[ans].x;
    }
};
} // namespace detail

// 相等键共享节点，删完后槽位可复用。k 从 0 开始，顺序由 Compare 决定。
// cp::OrderedTreap<int> t;
// t.insert(4);
// t.insert(1);
// t.insert(1);
// assert(t.rank(4) == 2 && t.count(1) == 2 && t.upper_bound(1) == 4);
template <class T, class Compare = std::less<T>> class OrderedTreap {
    detail::OrderedTree<T, Compare, false> tree;
    int root = -1;

  public:
    OrderedTreap() : OrderedTreap(std::random_device{}()) {}
    explicit OrderedTreap(std::uint64_t seed, Compare cmp = {}) : tree(seed, std::move(cmp)) {}
    int size() const { return tree.size(root); }
    int node_count() const { return tree.nodes(); }
    void insert(const T &x) { root = tree.change(root, x, 1); }
    bool erase(const T &x) {
        int before = size();
        root = tree.change(root, x, -1);
        return before != size();
    }
    int rank(const T &x) const { return tree.rank(root, x); }
    int rank_upper(const T &x) const { return tree.rank(root, x, true); }
    int count(const T &x) const { return tree.count(root, x); }
    T kth(int k) const { return tree.kth(root, k); }
    std::optional<T> lower_bound(const T &x) const { return tree.bound(root, x, false); }
    std::optional<T> upper_bound(const T &x) const { return tree.bound(root, x, true); }
};
} // namespace cp


// CUT begin
namespace cp {
// 版本 0 是空集。删除不存在的键仍返回新版本号，复用原根。
// cp::PersistentTreap<int> t;
// int a = t.insert(0, 4), b = t.insert(a, 1);
// int c = t.erase(b, 4);
// assert(t.kth(b, 1) == 4 && t.size(c) == 1 && t.rank(a, 4) == 0);
template <class T, class Compare = std::less<T>> class PersistentTreap {
    detail::OrderedTree<T, Compare, true> tree;
    std::vector<int> roots{-1};
    int save(int p) {
        roots.push_back(p);
        return versions() - 1;
    }

  public:
    PersistentTreap() : PersistentTreap(std::random_device{}()) {}
    explicit PersistentTreap(std::uint64_t seed, Compare cmp = {}) : tree(seed, std::move(cmp)) {}
    int versions() const { return int(roots.size()); }
    int node_count() const { return tree.nodes(); }
    int fork(int v) { return save(roots.at(v)); }
    int insert(int v, const T &x) { return save(tree.change(roots.at(v), x, 1)); }
    int erase(int v, const T &x) { return save(tree.change(roots.at(v), x, -1)); }
    int size(int v) const { return tree.size(roots.at(v)); }
    int rank(int v, const T &x) const { return tree.rank(roots.at(v), x); }
    int rank_upper(int v, const T &x) const { return tree.rank(roots.at(v), x, true); }
    int count(int v, const T &x) const { return tree.count(roots.at(v), x); }
    T kth(int v, int k) const { return tree.kth(roots.at(v), k); }
    std::optional<T> lower_bound(int v, const T &x) const {
        return tree.bound(roots.at(v), x, false);
    }
    std::optional<T> upper_bound(int v, const T &x) const {
        return tree.bound(roots.at(v), x, true);
    }
};
} // namespace cp
