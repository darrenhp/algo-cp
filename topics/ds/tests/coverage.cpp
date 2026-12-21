#include "tests/seed.hpp"
#include "ds/compress.hpp"
#include "ds/kd_tree.hpp"
#include "ds/li_chao.hpp"
#include "ds/merge_sort_tree.hpp"
#include "ds/mo.hpp"
#include "ds/mo_updates.hpp"
#include "ds/persistent_queue.hpp"
#include "ds/persistent_segtree.hpp"
#include "ds/range_tree.hpp"
#include "ds/rectangle_union.hpp"
#include "ds/slope_trick.hpp"
#include "ds/sparse_table.hpp"
#include "ds/unionfind.hpp"
#include "ds/monotone_queue.hpp"
#include <random>
#include <set>

std::mt19937 gen(test_seed(7842));
int pick(int n) {
    return gen() % n;
}
void ranges(int n) {
    std::vector<int> a(n);
    cp::SlopeTrick<long long> f;
    for (auto &x : a) {
        x = pick(17) - 8;
        f.add_abs(x);
    }
    cp::Compress<int> c(a);
    auto sorted = a;
    std::sort(sorted.begin(), sorted.end());
    auto q = f.get_min();
    long long cost = 0;
    for (int x : a) {
        assert(c[c.id(x)] == x);
        cost += std::abs(x - sorted[n / 2]);
    }
    assert(q.min == cost && q.lo == sorted[(n - 1) / 2] && q.hi == sorted[n / 2]);
    cp::MinSparseTable<int> st(a);
    cp::MaxSparseTable<int> mx(a);
    auto positive = a;
    for (int &x : positive) x = std::abs(x);
    cp::GcdSparseTable<int> gcd(positive);
    assert(cp::GcdSparseTable<int>().prod(0, 0) == 0);
    cp::MergeSortTree<int> tree(a);
    cp::MosAlgorithm mo;
    auto live = a, expected = a;
    cp::MosAlgorithmWithUpdate<int> timed(live);
    std::vector<int> plain, updated;
    for (int i = 0; i < 80; i++) {
        int l = pick(n + 1), r = pick(n + 1), x = pick(20) - 10;
        if (l > r) std::swap(l, r);
        auto b = a.begin() + l, e = a.begin() + r;
        assert(st.prod(l, r) == (l == r ? std::numeric_limits<int>::max() : *std::min_element(b, e)));
        assert(mx.prod(l, r) == (l == r ? std::numeric_limits<int>::lowest() : *std::max_element(b, e)));
        assert(gcd.prod(l, r) == std::accumulate(b, e, 0, std::gcd<int,int>));
        assert(tree.count_less(l, r, x) == std::count_if(b, e, [&](int t) { return t < x; }));
        mo.add_range(l, r);
        plain.push_back(std::accumulate(b, e, 0));
        if (pick(2)) {
            int p = pick(n);
            timed.add_update(p, x);
            expected[p] = x;
        }
        timed.add_range(l, r);
        updated.push_back(std::accumulate(expected.begin() + l, expected.begin() + r, 0));
    }
    auto check = [](auto &m, auto &data, auto &ans) {
        int sum = 0, count = 0;
        m.run([&](int i) { sum += data[i]; }, [&](int i) { sum -= data[i]; },
              [&](int i) {
                  assert(sum == ans[i]);
                  ++count;
              });
        assert(count == int(ans.size()));
    };
    check(mo, a, plain);
    check(timed, live, updated);
    cp::MonotoneQueue<int> lo;
    cp::MonotoneQueue<int, std::greater<int>> hi;
    for (int k = 0; k <= n; k++) {
        lo.clear();
        hi.clear();
        assert(lo.empty() && hi.empty());
        int left = 0;
        for (int i = 0; i < n; ++i) {
            int value = a[i];
            lo.push(i, value);
            hi.push(i, value);
            value = 1000;
            // k = 0 exercises variable windows, including empty ones.
            left = k ? std::max(0, i - k + 1) : left + pick(i + 2 - left);
            lo.expire_before(left);
            hi.expire_before(left);
            assert(lo.empty() == (left > i) && hi.empty() == (left > i));
            if (left > i) continue;
            auto begin = a.begin() + left, end = a.begin() + i + 1;
            auto mn = std::min_element(begin, end), mx = std::max_element(begin, end);
            assert(lo.best().index == mn - a.begin() && lo.best().value == *mn);
            assert(hi.best().index == mx - a.begin() && hi.best().value == *mx);
        }
    }
}
void history(int n) {
    cp::PersistentQueue<int, 10> queue;
    cp::PersistentSegTree<int, [](int x, int y) { return x + y; },
                           []() {
                               return 0;
                           }>
        tree(n);
    std::vector roots{tree.get_root()};
    std::vector<std::vector<int>> a(1, std::vector<int>(n)), queues(1);
    cp::UnionFind d(n);
    std::vector<int> label(n);
    std::iota(label.begin(), label.end(), 0);
    for (int i = 1; i <= 150; i++) {
        int v = pick(i), p = pick(n), x = pick(n);
        bool merged = d.unite(p, x);
        int u = label[p], w = label[x];
        assert(merged == (u != w));
        std::replace(label.begin(), label.end(), u, w);
        assert(d.count(x) == std::count(label.begin(), label.end(), w));
        a.push_back(a[v]);
        a.back()[p] = x;
        roots.push_back(tree.set(roots[v], p, x));
        int j = pick(i + 1);
        assert(tree.prod(roots[j], 0, n) == std::accumulate(a[j].begin(), a[j].end(), 0));
        queues.push_back(queues[v]);
        if (queues[v].empty() || pick(2)) {
            int id = queue.push(v, x);
            assert(id == i);
            queues.back().push_back(x);
        } else {
            auto [id, y] = queue.pop(v);
            assert(id == i && y == queues[v].front());
            queues.back().erase(queues.back().begin());
        }
    }
}
void plane(int n) {
    cp::AreaOfUnionOfRectangles<long long> area;
    cp::RangeTreeBit<int, +[](int &a, int b) { a += b; }, +[](int &a, int b) { a -= b; },
                      +[]() { return 0; }, int>
        t;
    std::vector<std::pair<int, int>> points;
    std::set<std::pair<int, int>> covered;
    for (int i = 0; i < n; i++) {
        int x = pick(10), y = pick(10);
        points.emplace_back(x, y);
        t.add_point(x, y);
        int r = x + 1 + pick(6), h = y + 1 + pick(6);
        area.add_rectangle(x, r, y, h);
        for (int u = x; u < r; u++) {
            for (int v = y; v < h; v++)
                covered.emplace(u, v);
        }
    }
    assert(area.solve() == (int)covered.size());
    cp::KdTree<int> kd(points);
    t.build();
    for (auto [x, y] : points)
        t.add(x, y, 1);
    for (int i = 0; i < 80; i++) {
        int l = pick(10), r = l + pick(8), a = pick(10), b = a + pick(8);
        std::vector<int> want;
        for (int j = 0; j < n; j++) {
            auto [x, y] = points[j];
            if (l <= x && x <= r && a <= y && y <= b) want.push_back(j);
        }
        auto got = kd.get_rect(l, r, a, b);
        std::sort(got.begin(), got.end());
        assert(got == want);
        assert(t.sum(l, r + 1, a, b + 1) == int(want.size()));
    }
}
void lines(int n) {
    cp::LiChaoTree<long long, __int128> t;
    std::vector<long long> xs(n), best(n, 100000);
    for (int i = 0; i < n; i++)
        xs[i] = 3 * i - n;
    t.init(xs);
    for (int i = 0; i < 60; i++) {
        int a = pick(21) - 10, b = pick(51) - 25, l = pick(4 * n) - n, r = l + pick(3 * n);
        if (i % 7 == 6) {
            l = -n;
            r = 2 * n;
            t.add_line(a, b);
        } else
            t.add_segment(l, r, a, b);
        for (int j = 0; j < n; j++) {
            auto x = xs[j];
            if (l <= x && x < r) best[j] = std::min(best[j], a * x + b);
            auto res = t.get(x);
            assert(res.is_valid == (best[j] != 100000));
            if (res.is_valid) assert(res.minval == best[j]);
        }
    }
}
template <int D> void queue_history(unsigned seed) {
    cp::PersistentQueue<int, D> q;
    std::mt19937 rng(seed);
    std::vector<std::vector<int>> versions(1);
    for (int step = 1; step <= 500; ++step) {
        int v = rng() % 3 ? step - 1 : rng() % step;
        auto a = versions[v];
        int id;
        if (rng() % 7 == 0) {
            id = q.fork(v);
        } else if (a.empty() || (a.size() < (1ULL << (D + 1)) && rng() % 2)) {
            id = q.push(v, step);
            a.push_back(step);
        } else {
            auto [next, x] = q.pop(v);
            assert(x == a.front());
            a.erase(a.begin());
            id = next;
        }
        assert(id == step);
        versions.push_back(a);
        for (int t : {v, id, int(rng() % step)}) {
            const auto &ref = versions[t];
            assert(q.empty(t) == ref.empty());
            assert(q.size[t] == int(ref.size()));
            if (ref.empty()) continue;
            assert(q.front(t) == ref.front() && q.back(t) == ref.back());
            for (int i = 0; i < int(ref.size()); ++i)
                assert(q.get(t, i) == ref[i]);
        }
    }
}
int main() {
    queue_history<0>(gen());
    queue_history<2>(gen());
    queue_history<30>(gen());
    for (int n = 1; n <= 65; n++) {
        ranges(n);
        history(n);
        plane(n);
        lines(n);
    }
}
