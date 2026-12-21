#pragma once
#include "beats.hpp"

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {
// 区间加、取 min 与历史最大值。要求所有和、差与累积增量均在 long long 内。
struct HistoryBeatsAction {
    using T = long long;
    static constexpr T low = std::numeric_limits<T>::lowest();
    struct S {
        T sum = 0, hi = low, second = low, hist = low;
        int len = 0, cnt = 0;
        bool fail = false;
    };
    static S e() { return {}; }
    static S leaf(T x) { return {x, x, low, x, 1, 1}; }
    static S op(S a, S b) {
        T h = std::max(a.hi, b.hi);
        return {a.sum + b.sum,
                h,
                std::max(a.hi == h ? a.second : a.hi, b.hi == h ? b.second : b.hi),
                std::max(a.hist, b.hist),
                a.len + b.len,
                (a.hi == h ? a.cnt : 0) + (b.hi == h ? b.cnt : 0)};
    }
    struct Shift {
        T delta = 0, peak = 0;
        void append(Shift t) {
            peak = std::max(peak, delta + t.peak);
            delta += t.delta;
        }
    };
    struct F {
        Shift top, rest;
        T key = 0;
        bool cap = false;
        // 原始 chmin 的 key 是上界。成功后 key 记录操作前的最大值，供子节点辨认分组。
        F prepare(S s) const {
            if (cap) {
                if (s.hi <= key) return {};
                if (s.cnt < s.len && s.second >= key) return *this;
                return {{key - s.hi, 0}, {}, s.hi};
            }
            if (s.hi != key) return {rest, rest, s.hi};
            return *this;
        }
    };
    static F id() { return {}; }
    static F add(T x) {
        Shift a{x, std::max(T(0), x)};
        return {a, a};
    }
    static F chmin(T x) { return {{}, {}, x, true}; }
    static F composition(F f, F g) {
        // 只有两组增量不同的标记需要保留分界。回推到旧标记执行前的最大值。
        if (f.top.delta != f.rest.delta) g.key = f.key - g.top.delta;
        g.top.append(f.top);
        g.rest.append(f.rest);
        return g;
    }
    static S mapping(F f, S s) {
        if (f.cap) {
            s.fail = true;
            return s;
        }
        if (!s.len) return s;
        // 最大值组始终严格领先，段内峰值只需看该组。
        s.hist = std::max(s.hist, s.hi + f.top.peak);
        s.sum += f.top.delta * s.cnt + f.rest.delta * (s.len - s.cnt);
        s.hi += f.top.delta;
        if (s.cnt < s.len) s.second += f.rest.delta;
        return s;
    }
};

// cp::HistoryBeats t({9, 7, 3});
// t.add(0, 3, 4);
// t.chmin(0, 3, 11);
// assert(t.max(0, 3) == 11 && t.history(0, 1) == 13);
class HistoryBeats {
    using A = HistoryBeatsAction;
    using T = long long;
    Beats<A> t;

  public:
    explicit HistoryBeats(const std::vector<T> &a) : t(make_beats<A>(a)) {}
    void add(int l, int r, T x) { t.apply(l, r, A::add(x)); }
    void chmin(int l, int r, T x) { t.apply(l, r, A::chmin(x)); }
    T sum(int l, int r) { return t.prod(l, r).sum; }
    T max(int l, int r) {
        assert(l < r);
        return t.prod(l, r).hi;
    }
    T history(int l, int r) {
        assert(l < r);
        return t.prod(l, r).hist;
    }
};
}
