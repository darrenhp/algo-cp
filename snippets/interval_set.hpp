#pragma once
#include <algorithm>
#include <cassert>
#include <iterator>
#include <map>

// CUT begin
namespace cp {

// 区间集合与动态 MEX · O(log n + s) · CP DS
// 所有区间为 [l,r)，s 为被移除的段数。size 返回覆盖整数个数，长度和须在 long long 内。
// cp::IntervalSet s;
// s.insert(0, 4);
// s.insert(4, 8);
// s.erase(2, 5);
// assert(s.next_missing(0) == 2 && s.size() == 5);
class IntervalSet {
    using I = long long;
    std::map<I, I> runs;
    I len = 0;

  public:
    I size() const { return len; }
    I next_missing(I x) const {
        auto it = runs.upper_bound(x);
        return it == runs.begin() ? x : std::max(x, std::prev(it)->second);
    }
    bool contains(I x) const { return next_missing(x) != x; }
    void insert(I l, I r) {
        assert(l <= r);
        if (l == r) return;
        auto it = runs.lower_bound(l);
        if (it != runs.begin() && std::prev(it)->second >= l) --it;
        while (it != runs.end() && it->first <= r) {
            l = std::min(l, it->first);
            r = std::max(r, it->second);
            len -= it->second - it->first;
            it = runs.erase(it);
        }
        runs[l] = r;
        len += r - l;
    }
    void erase(I l, I r) {
        assert(l <= r);
        if (l == r) return;
        auto it = runs.lower_bound(l);
        if (it != runs.begin() && std::prev(it)->second > l) --it;
        while (it != runs.end() && it->first < r) {
            auto [a, b] = *it;
            it = runs.erase(it);
            len -= std::min(b, r) - std::max(a, l);
            if (a < l) runs[a] = l;
            if (r < b) {
                runs[r] = b;
                break;
            }
        }
    }
};

} // namespace cp
