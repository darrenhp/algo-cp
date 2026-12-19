#pragma once
#include <cassert>
#include <deque>
#include <random>
#include <vector>

// CUT begin
namespace cp {

// 可持久化有序多重集。每次增删返回新版本，rank 严格小于，kth 从 0 起。
// cp::PersistentTreap<int> t;
// int a=t.insert(0,4), b=t.insert(a,1);
// int c=t.erase(b,4);
// assert(t.kth(b,1)==4 && t.size(c)==1 && t.rank(a,4)==0);
template <class T> class PersistentTreap {
    struct Node {
        T x;
        unsigned priority;
        int l = -1, r = -1, cnt = 1, size = 1;
    };
    std::deque<Node> pool;
    std::vector<int> roots = {-1};
    std::mt19937 rng{std::random_device{}()};
    int count(int p) const { return p < 0 ? 0 : pool[p].size; }
    int save(Node u) {
        u.size = u.cnt + count(u.l) + count(u.r);
        pool.push_back(u);
        return int(pool.size()) - 1;
    }
    int join(int a, int b) {
        if (a < 0) return b;
        if (b < 0) return a;
        if (pool[a].priority > pool[b].priority) {
            Node u = pool[a];
            u.r = join(u.r, b);
            return save(u);
        }
        Node u = pool[b];
        u.l = join(a, u.l);
        return save(u);
    }
    int change(int p, const T &x, int delta) {
        if (p < 0) return delta < 0 ? -1 : save({x, unsigned(rng())});
        Node u = pool[p];
        if (!(x < u.x) && !(u.x < x)) {
            u.cnt += delta;
            return u.cnt ? save(u) : join(u.l, u.r);
        }
        bool left = x < u.x;
        int &link = left ? u.l : u.r;
        int q = change(link, x, delta);
        if (q == link) return p;
        link = q;
        if (q < 0 || pool[q].priority <= u.priority) return save(u);
        // 旋转只修改局部副本，防止写入旧版本的子树。
        Node v = pool[q];
        int &inner = left ? v.r : v.l;
        link = inner;
        inner = save(u);
        return save(v);
    }
    int edit(int version, const T &x, int d) {
        roots.push_back(change(roots.at(version), x, d));
        return int(roots.size()) - 1;
    }

  public:
    int insert(int v, const T &x) { return edit(v, x, 1); }
    int erase(int v, const T &x) { return edit(v, x, -1); }
    int size(int v) const { return count(roots.at(v)); }
    int rank(int v, const T &x) const {
        int ans = 0, p = roots.at(v);
        while (p >= 0) {
            auto &u = pool[p];
            if (u.x < x)
                ans += count(u.l) + u.cnt, p = u.r;
            else
                p = u.l;
        }
        return ans;
    }
    T kth(int v, int k) const {
        assert(0 <= k && k < size(v));
        int p = roots.at(v);
        while (true) {
            auto &u = pool[p];
            int s = count(u.l);
            if (k < s)
                p = u.l;
            else if (k < s + u.cnt)
                return u.x;
            else
                k -= s + u.cnt, p = u.r;
        }
    }
};

} // namespace cp
