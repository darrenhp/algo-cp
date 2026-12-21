#ifndef CP_DP_OCCURRENCE_COST_HPP
#define CP_DP_OCCURRENCE_COST_HPP
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>
namespace cp {
// Arbitrary integer labels. O(n log n) preprocessing, O(1) per endpoint step.
// Minimize Pairs or Span, maximize Distinct with window_partition.
class OccurrenceCost {
  public:
    enum Metric { Pairs, Distinct, Span };

  private:
    Metric metric;
    std::vector<int> a, prev, next, count;
    int l = 0, r = 0;
    long long value = 0;
    // Contribution relative to the other elements, after removal or before insertion.
    int delta(int i, bool left) const {
        int c = count[a[i]];
        if (metric == Pairs) return c;
        if (metric == Distinct) return !c;
        if (!c) return 0;
        return left ? next[i] - i : i - prev[i];
    }
    void change(int i, bool left, bool add) {
        int &c = count[a[i]];
        if (!add) --c;
        value += (add ? 1 : -1) * delta(i, left);
        if (add) ++c;
    }

  public:
    OccurrenceCost(std::vector<int> labels, Metric kind) : metric(kind), a(std::move(labels)) {
        int n = a.size();
        auto keys = a;
        std::sort(keys.begin(), keys.end());
        prev.resize(n);
        next.resize(n);
        count.resize(n);
        std::vector<int> last(n, -1);
        for (int i = 0; i < n; ++i) {
            int &v = a[i];
            v = std::lower_bound(keys.begin(), keys.end(), v) - keys.begin();
            prev[i] = last[v];
            if (last[v] >= 0) next[last[v]] = i;
            last[v] = i;
        }
    }
    long long operator()(int begin, int end) {
        assert(0 <= begin && begin <= end && end <= int(a.size()));
        while (l > begin) change(--l, true, true);
        while (r < end) change(r++, false, true);
        while (l < begin) change(l++, true, false);
        while (r > end) change(--r, false, false);
        return value;
    }
};
} // namespace cp
#endif
