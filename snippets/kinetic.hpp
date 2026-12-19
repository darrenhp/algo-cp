#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 动态锦标赛树 · 参考 darrenhp-ex/kinetic_tournament.hpp 与 CF blog 82094
// 按下标维护直线，整数时间从 0 单调前进。set 与非空 [l,r) 最小值 O(log n)。
// cp::KineticMin t({{2, 0}, {-1, 6}});
// t.advance(2);
// assert(t.argmin(0, 2) == 1 && t.get(0, 2) == 4);
class KineticMin {
    using T = long long;
    using Wide = __int128;
    using Line = std::pair<T, T>;
    static constexpr Wide infinity = Wide(1) << 100;
    struct Node {
        int id = -1;
        Wide until = infinity;
    };
    int n;
    T now = 0;
    std::vector<Line> lines;
    std::vector<Node> t;
    Wide eval(int i) const { return Wide(lines[i].first) * now + lines[i].second; }
    int winner(int a, int b) const {
        if (a == -1) return b;
        if (b == -1) return a;
        if (eval(a) != eval(b)) return eval(a) < eval(b) ? a : b;
        if (lines[a].first != lines[b].first) return lines[a].first < lines[b].first ? a : b;
        return std::min(a, b);
    }
    void pull(int p) {
        auto x = t[2 * p], y = t[2 * p + 1];
        int a = x.id, b = y.id;
        if (winner(a, b) == b) std::swap(a, b);
        Wide until = std::min(x.until, y.until);
        Wide diff = Wide(lines[a].first) - lines[b].first;
        if (diff > 0) {
            // 两条线在时刻 ceil((b截距-a截距)/diff) 首次交换优先级
            Wide gap = Wide(lines[b].second) - lines[a].second;
            until = std::min(until, (gap + diff - 1) / diff);
        }
        t[p] = {a, until};
    }
    void refresh(int p) {
        if (p >= n || t[p].until > now) return;
        refresh(p * 2);
        refresh(p * 2 + 1);
        pull(p);
    }

  public:
    explicit KineticMin(const std::vector<Line> &v) : n(v.size()), lines(v), t(2 * n) {
        assert(n > 0);
        for (int i = 0; i < n; i++)
            t[n + i].id = i;
        for (int p = n - 1; p; p--)
            pull(p);
    }
    void advance(T time) {
        assert(time >= now);
        now = time;
        refresh(1);
    }
    void set(int i, T a, T b) {
        assert(0 <= i && i < n);
        lines[i] = {a, b};
        for (int p = (n + i) / 2; p; p /= 2)
            pull(p);
    }
    int argmin(int l, int r) const {
        assert(0 <= l && l < r && r <= n);
        int id = -1;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) id = winner(id, t[l++].id);
            if (r & 1) id = winner(id, t[--r].id);
        }
        return id;
    }
    Wide get(int l, int r) const { return eval(argmin(l, r)); }
};

} // namespace cp
