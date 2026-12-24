#pragma once
#include "lazy_segtree.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <functional>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {

// 吉司机线段树 · 均摊 O(log² n)
// 参考并致谢 hitonanode/cplib-cpp/segmenttree/trees/range-chmin-chmax-add-range-sum.hpp
// 使用 [l,r)，INF 要超过所有实际极值且为偏移预留空间。时间界为均摊。
// using B = cp::RangeChminChmaxAddRangeSum<long long, (1LL << 60)>;
// B::SegTreeBase s(std::vector<B::S>{B::leaf(9), B::leaf(6), B::leaf(1)});
// s.apply(0, 3, B::chmin(6));
// s.apply(0, 2, B::add(1));
// assert(s.prod(0, 3).sum == 15);

template <class S, auto op, auto e, class F, auto mapping, auto composition, auto id>
class SegTreeBeats : public cp::LazySegTreeBase<S, op, e, F, mapping, composition, id> {
    using Base = cp::LazySegTreeBase<S, op, e, F, mapping, composition, id>;

  public:
    using Base::LazySegTreeBase;

    // 对 0 基 [l,r) 作用 f。accept 在整段可直接处理时返回 true，否则细分，叶子必须接受。
    // 回调只观察本次操作，旧标记下传不触发。不要在回调中访问同一棵树。
    void apply_chunks(int l, int r, F f, auto &&accept) {
        assert(0 <= l && l <= r && r <= Base::_n);
        if (l == r) return;
        auto visit = [&](auto &&self, int k, int a, int b) -> void {
            if (r <= a || b <= l) return;
            if (l <= a && b <= r && accept(std::as_const(Base::d[k]))) {
                all_apply(k, f);
                return;
            }
            assert(k < Base::size);
            Base::push(k);
            int m = a + (b - a) / 2;
            self(self, 2 * k, a, m);
            self(self, 2 * k + 1, m, b);
            Base::update(k);
        };
        visit(visit, 1, 0, Base::size);
    }

  private:
    void all_apply(int k, F f) override {
        // 依赖当前节点的操作先转成可合成的标记。失败时只向下传原始操作。
        F tag = f;
        if constexpr (requires { f.prepare(Base::d[k]); }) tag = f.prepare(Base::d[k]);
        S next = mapping(tag, Base::d[k]);
        if (!next.fail) {
            Base::d[k] = next;
            if (k < Base::size) Base::lz[k] = composition(tag, Base::lz[k]);
            return;
        }
        assert(k < Base::size);
        Base::push(k);
        all_apply(2 * k, f);
        all_apply(2 * k + 1, f);
        Base::update(k);
    }
};

// 规则与 LazySegTree 相同，额外要求 S::fail。失败时整段下传，再用 op 重建。
template <class A>
using Beats =
    SegTreeBeats<typename A::S, A::op, A::e, typename A::F, A::mapping, A::composition, A::id>;

template <class A, class T> Beats<A> make_beats(const std::vector<T> &values) {
    std::vector<typename A::S> leaves;
    leaves.reserve(values.size());
    for (const auto &x : values)
        leaves.push_back(A::leaf(x));
    return Beats<A>(leaves);
}

template <typename Num, Num INF> struct RangeChminChmaxAddRangeSum {
    static_assert(std::is_signed<Num>::value, "Num must be signed");

    struct S {
        Num lo, hi, lo2, hi2, sum;
        unsigned sz, nlo, nhi;
        bool fail;
        S() : lo(INF), hi(-INF), lo2(INF), hi2(-INF), sum(0), sz(0), nlo(0), nhi(0), fail(0) {}
        S(Num x, unsigned sz_)
            : lo(x), hi(x), lo2(INF), hi2(-INF), sum(x * sz_), sz(sz_), nlo(sz_), nhi(sz_),
              fail(0) {}

        template <class OStream> friend OStream &operator<<(OStream &os, const S s) {
            return os << "[(" << s.lo << "x" << s.nlo << ", " << s.lo2 << ", " << s.hi2 << ", "
                      << s.hi << "x" << s.nhi << "), sz=" << s.sz << ", sum=" << s.sum << "]";
        }
    };

  private:
    static Num second_lowest(Num a, Num a2, Num c, Num c2) noexcept {
        assert(a <= a2);
        assert(c <= c2);
        return a == c ? std::min(a2, c2) : a2 <= c ? a2 : c2 <= a ? c2 : std::max(a, c);
    }

    static Num second_highest(Num a, Num a2, Num b, Num b2) noexcept {
        assert(a >= a2);
        assert(b >= b2);
        return a == b ? std::max(a2, b2) : a2 >= b ? a2 : b2 >= a ? b2 : std::min(a, b);
    }

  public:
    static S e() { return S(); }

    static S op(S l, S r) {
        if (l.lo > l.hi) return r;
        if (r.lo > r.hi) return l;
        S ret;
        ret.lo = std::min(l.lo, r.lo);
        ret.hi = std::max(l.hi, r.hi);
        ret.lo2 = second_lowest(l.lo, l.lo2, r.lo, r.lo2);
        ret.hi2 = second_highest(l.hi, l.hi2, r.hi, r.hi2);
        ret.sum = l.sum + r.sum;
        ret.sz = l.sz + r.sz;
        ret.nlo = l.nlo * (l.lo <= r.lo) + r.nlo * (r.lo <= l.lo);
        ret.nhi = l.nhi * (l.hi >= r.hi) + r.nhi * (r.hi >= l.hi);
        return ret;
    }

    struct F {
        Num lb, ub, bias;
        F() : lb(-INF), ub(INF), bias(0) {}
        F(Num chmax_, Num chmin_, Num add) : lb(chmax_), ub(chmin_), bias(add) {}
    };

    static F composition(F fnew, F fold) {
        F ret;
        ret.lb = std::max(std::min(fold.lb + fold.bias, fnew.ub), fnew.lb) - fold.bias;
        ret.ub = std::min(std::max(fold.ub + fold.bias, fnew.lb), fnew.ub) - fold.bias;
        ret.bias = fold.bias + fnew.bias;
        return ret;
    }

    static F id() { return F(); }

    static S mapping(F f, S x) {
        if (x.sz == 0) return e();

        if (x.lo == x.hi or f.lb == f.ub or f.lb >= x.hi or f.ub <= x.lo) {
            return S(std::min(std::max(x.lo, f.lb), f.ub) + f.bias, x.sz);
        }

        // 当前恰有两种值，分别修正两个极值。
        if (x.lo2 == x.hi) {
            x.lo = x.hi2 = std::max(x.lo, f.lb) + f.bias;
            x.hi = x.lo2 = std::min(x.hi, f.ub) + f.bias;
            x.sum = x.lo * x.nlo + x.hi * x.nhi;
            return x;
        }

        if (f.lb < x.lo2 and f.ub > x.hi2) {
            Num nxt_lo = std::max(x.lo, f.lb), nxt_hi = std::min(x.hi, f.ub);
            x.sum += (nxt_lo - x.lo) * x.nlo - (x.hi - nxt_hi) * x.nhi + f.bias * x.sz;
            x.lo = nxt_lo + f.bias;
            x.hi = nxt_hi + f.bias;
            x.lo2 += f.bias;
            x.hi2 += f.bias;
            return x;
        }

        x.fail = 1;
        return x;
    }

  public:
    static F chmin(Num x) noexcept { return F(-INF, x, Num(0)); }
    static F chmax(Num x) noexcept { return F(x, INF, Num(0)); }
    static F add(Num x) noexcept { return F(-INF, INF, x); };

    static S leaf(Num x) noexcept { return S(x, 1); }
    // 表示连续 count 个相同值，单点构造使用 leaf。
    static S repeat(Num x, unsigned count) noexcept { return count ? S(x, count) : e(); }

    using SegTreeBase = Beats<RangeChminChmaxAddRangeSum>;

    // 0 基 [l,r) 截断并报告变化。调用 emit(原值,新值,数量)，同一原值可能分批出现。
    static void chmin_each(SegTreeBase &tree, int l, int r, Num x, auto &&emit) {
        tree.apply_chunks(l, r, chmin(x), [&](const S &s) {
            if (s.hi <= x) return true;
            if (s.hi2 > x) return false;
            emit(s.hi, x, s.nhi);
            return true;
        });
    }
    static void chmax_each(SegTreeBase &tree, int l, int r, Num x, auto &&emit) {
        tree.apply_chunks(l, r, chmax(x), [&](const S &s) {
            if (s.lo >= x) return true;
            if (s.lo2 < x) return false;
            emit(s.lo, x, s.nlo);
            return true;
        });
    }
    // 0 基单点覆盖，值未变化时不回调。
    static void set_each(SegTreeBase &tree, int i, Num x, auto &&emit) {
        Num old = tree.get(i).lo;
        if (old == x) return;
        tree.set(i, leaf(x));
        emit(old, x, 1u);
    }
};

template <class T = long long, T INF = std::numeric_limits<T>::max() / 4>
using ClampAddAction = RangeChminChmaxAddRangeSum<T, INF>;
}
