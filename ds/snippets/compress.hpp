#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 坐标离散化 · O(log n) 查询 · CP DS
// id 对未登记的键返回 −1。lower 和 upper 可返回 size()，反查时不能传入尾后下标。
// cp::Compress<int> c({9, -2, 9, 5});
// assert(c.id(5) == 1 && c.lower(6) == 2 && c[2] == 9);
template <class T> struct Compress {
    std::vector<T> vals;
    explicit Compress(std::vector<T> a) : vals(std::move(a)) {
        std::sort(vals.begin(), vals.end());
        vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    }
    int size() const { return vals.size(); }
    int lower(const T &x) const {
        return std::lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    }
    int upper(const T &x) const {
        return std::upper_bound(vals.begin(), vals.end(), x) - vals.begin();
    }
    int id(const T &x) const {
        int i = lower(x);
        return i < size() && vals[i] == x ? i : -1;
    }
    const T &operator[](int i) const {
        assert(0 <= i && i < size());
        return vals[i];
    }
};

} // namespace cp
