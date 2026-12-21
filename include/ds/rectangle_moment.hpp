#pragma once
#include <cassert>

// 矩形范围 [l,r) × [d,u)，使用原始坐标。
namespace cp {
// 对 [l,r) × [d,u) 做二维差分，回调依次收到 (x,y,带符号权值)。
template <class C, class T, class Emit> void rectangle_corners(C l, C r, C d, C u, T w, Emit emit) {
    assert(l <= r && d <= u);
    if (l == r || d == u) return;
    emit(l, d, w);
    emit(l, u, -w);
    emit(r, d, -w);
    emit(r, u, w);
}

// 只聚合 x0<x 且 y0<y 的差分点。所有中间乘积须在 T 范围内。
// auto m = cp::RectangleMoment<>::point(1, 2, 3);
// assert(m.eval(4, 6) == 36);
template <class T = long long> struct RectangleMoment {
    T w{}, wx{}, wy{}, wxy{};
    template <class C> static RectangleMoment point(C x, C y, T v) {
        return {v, T(v * x), T(v * y), T(v * x * y)};
    }
    RectangleMoment &operator+=(const RectangleMoment &b) {
        w += b.w;
        wx += b.wx;
        wy += b.wy;
        wxy += b.wxy;
        return *this;
    }
    RectangleMoment &operator-=(const RectangleMoment &b) {
        w -= b.w;
        wx -= b.wx;
        wy -= b.wy;
        wxy -= b.wxy;
        return *this;
    }
    template <class C> T eval(C x, C y) const { return (w * x - wx) * y - wy * x + wxy; }
};
}
