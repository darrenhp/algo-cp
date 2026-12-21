#ifndef CP_DP_FILL_LIS_HPP
#define CP_DP_FILL_LIS_HPP
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>
// 带空位的 LIS 与压缩还原 · (n+m) log(n+m)+k(n+m)
// k 个空位从 m 个候选中各取一个，候选不可重复使用。要求输出使严格 LIS 最长的完整序列。
namespace cp {
template <class T> std::vector<int> fill_lis(std::vector<T> &a, std::vector<T> pool, T hole) {
    int n = a.size(), m = pool.size();
    std::sort(pool.begin(), pool.end());
    std::vector<T> tail;
    std::vector<int> slot(n, -1);
    std::vector<std::vector<bool>> changed;
    for (int i = 0; i < n; ++i) {
        if (!(a[i] == hole)) {
            int j = std::lower_bound(tail.begin(), tail.end(), a[i]) - tail.begin();
            slot[i] = j;
            if (j == int(tail.size()))
                tail.push_back(a[i]);
            else
                tail[j] = a[i];
            continue;
        }
        int len = tail.size(), p = m;
        auto &mark = changed.emplace_back(len + 1);
        for (int j = len; j >= 0; --j) {
            while (p && (!j || tail[j - 1] < pool[p - 1])) --p;
            if (p == m || (j < len && !(pool[p] < tail[j]))) continue;
            mark[j] = true;
            if (j == len)
                tail.push_back(pool[p]);
            else
                tail[j] = pool[p];
        }
    }
    assert(int(changed.size()) <= m);
    int need = tail.size(), p = m;
    std::vector<int> path, unused;
    std::vector<bool> taken(m);
    for (int i = n - 1; i >= 0; --i) {
        if (slot[i] >= 0) {
            if (slot[i] != need - 1) continue;
        } else {
            auto &mark = changed.back();
            bool take = need && need <= int(mark.size()) && mark[need - 1];
            changed.pop_back();
            if (!take) {
                unused.push_back(i);
                continue;
            }
            while (p && !path.empty() && !(pool[p - 1] < a[path.back()])) --p;
            assert(p > 0);
            taken[--p] = true;
            a[i] = pool[p];
        }
        path.push_back(i);
        --need;
    }
    assert(need == 0);
    p = 0;
    for (int i : unused) {
        while (taken[p]) ++p;
        a[i] = pool[p++];
    }
    std::reverse(path.begin(), path.end());
    return path;
}
}
#endif
