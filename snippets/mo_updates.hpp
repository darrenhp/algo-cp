#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <numeric>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 带修莫队 · O(n⁵ᐟ³) 同阶 · darrenhp-ex/mos/mos_with_update.hpp
// 按时间交错登记 [l,r) 和赋值。对象借用数组并原地修改，运行后不会恢复原数组。内部替换使用右端增删回调，适合无序频数统计。
// std::vector<int> a{1, 2};
// cp::MosAlgorithmWithUpdate<int> m(a);
// m.add_range(0, 2);
// m.add_update(0, 5);
// m.add_range(0, 2);
// int s = 0;
// m.run([&](int i) { s += a[i]; }, [&](int i) { s -= a[i]; },
//       [&](int i) { assert(s == (i ? 7 : 3)); });
// Mo's algorithm with updates (带修莫队)
// - cp::MosAlgorithmWithUpdate<T> mo(a) : a 为初始数组 (即所有修改之前的状态), 模板内部会直接修改它.
// - add_range(l, r)   : Add [l, r) as query. 询问看到的是此前所有 add_update 已生效后的数组.
// - add_update(p, x)  : a[p] = x. 与 add_range 按时间顺序穿插调用即可.
// - run(Add, Remove, Query) : run Mo's algorithm.
//   - Add(i) / Remove(i) : 加入/删除第 i 个元素 (读取 a[i] 即可, 模板保证 a 的内容正确).
//   - Query(q) : Solve q-th problem.
// 注意: run 结束后 a 停在最后一个被处理询问的时间点, 不再是初始状态.
// Complexity: O(N^(5/3))
template <typename T> class MosAlgorithmWithUpdate {
    static const int INF = 1 << 30;
    int nmin, nmax;
    std::vector<T> &a;
    std::vector<int> upos;
    std::vector<T> uval;

  public:
    std::vector<std::pair<int, int>> ranges;
    std::vector<int> times; // times[q] = 询问 q 之前已发生的修改数

    MosAlgorithmWithUpdate(std::vector<T> &a) : nmin(INF), nmax(-INF), a(a) {}

    void add_range(int l, int r) {
        assert(l <= r);
        nmin = std::min(nmin, l);
        nmax = std::max(nmax, r);
        ranges.emplace_back(l, r);
        times.push_back(upos.size());
    }
    void add_update(int pos, T val) {
        assert(0 <= pos and pos < (int)a.size());
        upos.push_back(pos);
        uval.push_back(val);
    }

    template <typename F1, typename F2, typename F3, typename F4, typename F5>
    void run(F1 AddRight, F2 AddLeft, F3 RemoveRight, F4 RemoveLeft, F5 Query) {
        const int Q = ranges.size();
        if (!Q) return;
        const double n = std::max(1, nmax - nmin);
        const int szbucket = std::max(1, (int)std::cbrt(n * n * std::max<int>(1, upos.size()) / Q));

        auto lb = [&](int q) {
            return (ranges[q].first - nmin) / szbucket;
        };
        auto rb = [&](int q) {
            return (ranges[q].second - nmin) / szbucket;
        };

        std::vector<int> qs(Q);
        std::iota(qs.begin(), qs.end(), 0);
        std::sort(qs.begin(), qs.end(), [&](int q1, int q2) {
            int l1 = lb(q1), l2 = lb(q2);
            if (l1 != l2) return l1 < l2;
            int r1 = rb(q1), r2 = rb(q2);
            if (r1 != r2) return (l1 & 1) ? (r1 > r2) : (r1 < r2);
            return (r1 & 1) ? (times[q1] > times[q2]) : (times[q1] < times[q2]);
        });

        int l = ranges[qs[0]].first, r = l, t = 0;
        // 第 k 个修改的 "应用/撤销" (swap 后再来一次就是撤销)
        auto flip = [&](int k) {
            int p = upos[k];
            if (l <= p and p < r) {
                RemoveRight(p);
                std::swap(a[p], uval[k]);
                AddRight(p);
            } else {
                std::swap(a[p], uval[k]);
            }
        };
        for (auto q : qs) {
            while (r < ranges[q].second)
                AddRight(r++);
            while (l > ranges[q].first)
                AddLeft(--l);
            while (r > ranges[q].second)
                RemoveRight(--r);
            while (l < ranges[q].first)
                RemoveLeft(l++);
            while (t < times[q])
                flip(t++);
            while (t > times[q])
                flip(--t);
            assert(l == ranges[q].first and r == ranges[q].second and t == times[q]);
            Query(q);
        }
    }
    template <typename F1, typename F3, typename F5> void run(F1 Add, F3 Remove, F5 Query) {
        run(Add, Add, Remove, Remove, Query);
    }
};

} // namespace cp
