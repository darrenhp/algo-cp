#pragma once
#include <algorithm>
#include <cassert>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

// 返回原始点的下标，从 0 开始。
namespace cp {

// 二维 KD 树 · 最坏 O(n) 查询
// 参考并致谢 hitonanode/cplib-cpp/data_structure/kd_tree_2d.hpp
// get_rect(xmin,xmax,ymin,ymax) 用闭区间，允许空点集。输出顺序不保证有序。
// cp::KdTree<int> t({{0, 1}, {3, 2}, {5, 4}});
// assert(t.get_rect(2, 3, 1, 2).size() == 1);
// 参考 https://atcoder.jp/contests/abc234/submissions/28456735
template <class T> struct KdTree {
    std::vector<std::pair<T, T>> _ps;
    struct Node {
        T xmin, xmax, ymin, ymax;
        std::vector<int> ids;
        int lch, rch;
        template <class OStream> friend OStream &operator<<(OStream &os, const Node &n) {
            os << "{Node[" << n.xmin << ", " << n.xmax << "]x[" << n.ymin << ", " << n.ymax
               << "], ids=(";
            for (auto i : n.ids)
                os << i << ',';
            os << "), chs=" << n.lch << ',' << n.rch << '}';
            return os;
        }
    };
    std::vector<Node> _nodes;

    using Tpl = std::tuple<int, T, T>;
    std::vector<Tpl> _tmp;

    int _build(int l, int r, int nsplitx, int nsplity) {
        if (l >= r) return -1;
        T xmin = std::get<1>(_tmp[l]), xmax = xmin, ymin = std::get<2>(_tmp[l]), ymax = ymin;
        std::vector<int> ids(r - l);
        for (int i = l; i < r; ++i) {
            T x = std::get<1>(_tmp[i]), y = std::get<2>(_tmp[i]);
            if (x < xmin) xmin = x;
            if (x > xmax) xmax = x;
            if (y < ymin) ymin = y;
            if (y > ymax) ymax = y;
            ids[i - l] = std::get<0>(_tmp[i]);
        }
        const int _node_id = _nodes.size();
        _nodes.push_back({xmin, xmax, ymin, ymax, ids, -1, -1});

        bool split_x = (long double)xmax - xmin > (long double)ymax - ymin;
        if (nsplitx > 3) split_x = false;
        if (nsplity > 3) split_x = true;

        if (r - l > 1) {
            int c = (l + r) / 2;
            if (split_x) {
                std::nth_element(
                    _tmp.begin() + l, _tmp.begin() + c, _tmp.begin() + r,
                    [&](const Tpl &l, const Tpl &r) { return std::get<1>(l) < std::get<1>(r); });
                _nodes[_node_id].lch = _build(l, c, nsplitx + 1, 0);
                _nodes[_node_id].rch = _build(c, r, nsplitx + 1, 0);
            } else {
                std::nth_element(
                    _tmp.begin() + l, _tmp.begin() + c, _tmp.begin() + r,
                    [&](const Tpl &l, const Tpl &r) { return std::get<2>(l) < std::get<2>(r); });
                _nodes[_node_id].lch = _build(l, c, 0, nsplity + 1);
                _nodes[_node_id].rch = _build(c, r, 0, nsplity + 1);
            }
        }
        return _node_id;
    }

    void _initialize(const std::vector<std::pair<T, T>> &vs) {
        _ps = vs;
        _tmp.resize(_ps.size());
        for (int i = 0; i < int(vs.size()); ++i)
            _tmp[i] = std::make_tuple(i, vs[i].first, vs[i].second);
        _build(0, _tmp.size(), 0, 0);
    }
    KdTree(const std::vector<std::pair<T, T>> &vs) { _initialize(vs); }

    // 欧氏最近邻，返回原输入的 0 基编号。并列取编号最小者，无解返回 −1。
    // skip 可排除自身。整数坐标的距离平方须能用有符号 128 位表示。
    int nearest(T x, T y, int skip = -1) const {
        using D = std::conditional_t<std::is_integral_v<T>, __int128, long double>;
        auto bound = [&](int i) {
            const auto &v = _nodes[i];
            D dx = D(x) - std::clamp(x, v.xmin, v.xmax);
            D dy = D(y) - std::clamp(y, v.ymin, v.ymax);
            return dx*dx + dy*dy;
        };
        int ans = -1;
        D best{};
        auto visit = [&](auto &&self, int i, D dist) -> void {
            if (ans >= 0 && dist > best) return;
            const auto &v = _nodes[i];
            if (v.lch < 0) {
                int j = v.ids.front();
                if (j != skip && (ans < 0 || dist < best || j < ans)) {
                    ans = j;
                    best = dist;
                }
                return;
            }
            int a = v.lch, b = v.rch;
            D u = bound(a), w = bound(b);
            if (u > w) {
                std::swap(a,b);
                std::swap(u,w);
            }
            self(self,a,u);
            self(self,b,w);
        };
        if (!_nodes.empty()) visit(visit,0,bound(0));
        return ans;
    }

    std::vector<int> get_rect(T xmin, T xmax, T ymin, T ymax) const {
        // 枚举闭矩形 [xmin,xmax] × [ymin,ymax] 内的点。
        std::vector<int> ret;
        std::vector<int> _stack;
        if (_nodes.size()) _stack.push_back(0);
        while (!_stack.empty()) {
            const Node &now = _nodes[_stack.back()];
            _stack.pop_back();
            if (xmax < now.xmin or now.xmax < xmin or ymax < now.ymin or now.ymax < ymin) {
                ;
            } else if (xmin <= now.xmin and now.xmax <= xmax and ymin <= now.ymin and
                       now.ymax <= ymax) {
                ret.insert(ret.end(), now.ids.begin(), now.ids.end());
            } else {
                if (now.lch >= 0) _stack.push_back(now.lch);
                if (now.rch >= 0) _stack.push_back(now.rch);
            }
        }
        return ret;
    }
};

}
