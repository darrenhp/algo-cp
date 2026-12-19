#pragma once
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 可持久化数组 · O(log n) · CP DS
// 版本 0 用同一个值初始化 n 项。set(v,i,x) 返回新版本号，get(v,i) 不建点。
// cp::PersistentArray<int> a(8,-1);
// int x=a.set(0,3,7);
// int y=a.set(0,3,2);
// assert(a.get(x,3)==7 && a.get(y,3)==2 && a.get(0,3)==-1);
template <class T> class PersistentArray {
    struct Node {
        int ch[2];
        T value;
    };
    std::vector<Node> t;
    std::vector<int> roots = {0};
    int n;
    int put(int p, int i, T v) {
        int q = t.size();
        t.push_back(t[p]);
        if (!i)
            t[q].value = v;
        else {
            int b = i & 1;
            t[q].ch[b] = put(t[p].ch[b], i >> 1, v);
        }
        return q;
    }

  public:
    PersistentArray(int n, T initial) : t{{{0, 0}, initial}}, n(n) { assert(n >= 0); }
    int set(int version, int i, T value) {
        assert(0 <= i && i < n);
        roots.push_back(put(roots.at(version), i, value));
        return int(roots.size()) - 1;
    }
    T get(int version, int i) const {
        assert(0 <= i && i < n);
        int p = roots.at(version);
        for (; i; i >>= 1) p = t[p].ch[i & 1];
        return t[p].value;
    }
};

} // namespace cp
