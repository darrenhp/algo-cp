#pragma once
#include <cassert>
#include <iterator>
#include <set>

// CUT begin
namespace cp {

// 前 k 小之和 · 增删单个副本 O(log n)，查询 O(1)。
// cp::SmallestSum<int> s(2);
// s.insert(5);
// s.insert(2);
// s.insert(2);
// assert(s.sum()==4);
// s.erase(2);
// assert(s.sum()==7);
template <class T, class Sum = long long> class SmallestSum {
    std::multiset<T> lo, hi;
    int k;
    Sum total{};
    void balance() {
        while (int(lo.size()) > k) {
            auto it = std::prev(lo.end());
            total -= *it;
            hi.insert(*it);
            lo.erase(it);
        }
        while (int(lo.size()) < k && !hi.empty()) {
            auto it = hi.begin();
            total += *it;
            lo.insert(*it);
            hi.erase(it);
        }
    }

  public:
    explicit SmallestSum(int k) : k(k) { assert(k >= 0); }
    void insert(T x) {
        if (!lo.empty() && x <= *lo.rbegin())
            lo.insert(x), total += x;
        else
            hi.insert(x);
        balance();
    }
    bool erase(T x) {
        auto it = lo.find(x);
        if (it != lo.end())
            lo.erase(it), total -= x;
        else {
            it = hi.find(x);
            if (it == hi.end()) return false;
            hi.erase(it);
        }
        balance();
        return true;
    }
    // 调整 k 时每移动一项需 O(log n)
    void set_k(int count) {
        assert(count >= 0);
        k = count;
        balance();
    }
    Sum sum() const { return total; }
    int size() const { return lo.size() + hi.size(); }
};

} // namespace cp
