const shared = (() => {
  const versions = {
    ds: "b8fdc086542af5913942f78623de338ac7990668",
    graph: "fe3f31987567b557c8d6ce441a224d8a770f25fe",
    comb: "060889a9bfb219e8be168233e4478ab1940fdbae",
    game: "06029facec43e7d4aa68b840f555e9003a43e6af",
    string: "a063ef03219296202e2ec0b0289088a53d1a8fd1",
  };
  const sharedNames = [
    "comb/burnside",
    "comb/dp",
    "comb/fps",
    "comb/interpolation",
    "comb/modint",
    "comb/online",
    "comb/paths",
    "comb/recurrence",
    "comb/sets",
    "comb/probability",
    "comb/sequences",
    "ds/doubling",
    "ds/dynamic_bitset",
    "ds/fenwick_monoid",
    "ds/lazy_segtree",
    "ds/segtree",
    "ds/li_chao",
    "ds/line_container",
    "ds/max_subarray",
    "ds/monotone_cht",
    "ds/slope_trick",
    "ds/time_segment_tree",
    "ds/tropical_matrix",
    "ds/monotone_queue",
    "game/take_break_sg",
    "graph/dynamic/dynamic_mwis",
    "graph/flow/max_closure",
    "graph/flow/submodular_optimization_via_graph_cut",
    "graph/matching/linear_sum_assignment",
    "graph/optimization/hamilton",
    "graph/optimization/matroid_intersection",
    "graph/optimization/minimum_steiner_tree",
    "graph/structure/treewidth_two",
    "graph/tree/auxiliary_tree",
    "graph/tree/centroid_decomposition",
    "graph/tree/connected_knapsack",
    "graph/tree/distance_histogram",
    "graph/tree/dsu_on_tree",
    "graph/tree/hld",
    "graph/tree/long_chain",
    "graph/tree/reroot",
    "graph/tree/static_top_tree",
    "string/aho_corasick",
    "string/palindrome_dp",
    "string/sam",
    "string/sequence_dp",
    "string/eertree",
  ];
  const cpp20 = new Set([
    "ds/doubling",
    "ds/dynamic_bitset",
    "ds/fenwick_monoid",
    "ds/lazy_segtree",
    "ds/segtree",
    "graph/tree/long_chain",
  ]);
  function standardFor(names, example) {
    if (names.includes("strict_chain_2d")) return 23;
    return Math.max(
      example?.standard ?? 17,
      names.some((n) => cpp20.has(n)) ? 20 : 17,
    );
  }
  const license = `/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/`;
  function locate(name) {
    if (!sharedNames.includes(name)) throw Error("未知模块 " + name);
    const [repo, ...parts] = name.split("/");
    const path =
      (repo === "game" ? "cpp" : "snippets") + "/" + parts.join("/") + ".hpp";
    if (name === "ds/monotone_queue")
      return { repo, path, local: true, url: "../ds/" + path };
    const ref = versions[repo];
    return {
      repo,
      path,
      ref,
      url:
        "https://raw.githubusercontent.com/darrenhp/cp_" +
        repo +
        "/" +
        ref +
        "/" +
        path,
    };
  }
  // Only process the include guards used in the pinned standalone files.
  // Keep the source's own conditional compilation and licensing comments.
  // The HLD download also wraps C++20 TreeRanges and TreeSum. Keep only
  // the self-contained HLD block, including its input and layout helpers.
  function hldCore(raw) {
    const lines = raw.replace(/\r/g, "").split("\n");
    const start = lines.indexOf("#ifndef CPG_HLD");
    if (start < 0) throw Error("未找到 CPG_HLD");
    let depth = 0;
    for (let i = start; i < lines.length; ++i) {
      if (/^#if/.test(lines[i])) ++depth;
      if (/^#endif/.test(lines[i]) && --depth === 0)
        return lines.slice(start, i + 1).join("\n");
    }
    throw Error("CPG_HLD 未闭合");
  }
  function render(names, sources) {
    const guards = new Set(),
      includes = new Set();
    const code = [];
    for (const name of names) {
      const { url } = locate(name);
      const raw = sources.get(name);
      if (!raw || /^\s*</.test(raw) || !raw.includes("#include"))
        throw Error("无效头文件 " + name);
      const lines = [];
      let skip = 0;
      const source = name === "graph/tree/hld" ? hldCore(raw) : raw;
      for (const line of source.replace(/\r/g, "").split("\n")) {
        if (skip) {
          if (/^#if/.test(line)) ++skip;
          if (/^#endif/.test(line)) --skip;
          continue;
        }
        if (/^#pragma once/.test(line)) continue;
        const match = line.match(/^#ifndef ((?:CP_|CPG_)\w+)$/);
        if (match) {
          if (guards.has(match[1])) {
            skip = 1;
            continue;
          }
          guards.add(match[1]);
        }
        if (/^#include <[^>]+>$/.test(line)) {
          if (includes.has(line)) continue;
          includes.add(line);
        }
        lines.push(line);
      }
      if (skip) throw Error("不完整的头文件 " + name);
      code.push("// " + url + "\n" + lines.join("\n").trim());
    }
    if (names.some((n) => /^(ds|graph)\//.test(n))) code.push(license);
    return code.join("\n\n") + "\n";
  }
  const cache = new Map();
  function online(name) {
    if (!cache.has(name)) {
      const req = fetch(locate(name).url, {
        signal: AbortSignal.timeout(20000),
      })
        .then((res) => {
          if (!res.ok) throw Error(res.status);
          return res.text();
        })
        .catch((err) => {
          cache.delete(name);
          throw Error(
            name + " 读取失败，请检查 GitHub Raw 连接后重试。" + err.message,
          );
        });
      cache.set(name, req);
    }
    return cache.get(name);
  }
  async function build(names, compact, readLocal, readOther, combine, example) {
    const chosen = [...new Set(names)];
    const local = chosen.filter((n) => !n.includes("/")),
      external = chosen.filter((n) => n.includes("/"));
    const result = local.length
      ? combine(await Promise.all(local.map(readLocal)), compact)
      : { names: [], code: "" };
    if (external.length) {
      const sources = new Map();
      const queue = external.slice();
      await Promise.all(
        Array.from({ length: Math.min(5, queue.length) }, async () => {
          while (queue.length) {
            const name = queue.shift();
            sources.set(name, await readOther(name));
          }
        }),
      );
      result.code += render(external, sources);
      result.names.push(...external);
    }
    result.standard = standardFor(result.names, example);
    return result;
  }
  function partitionExample(task, title, metric, out) {
    const distinct = metric === "Distinct";
    const solve = metric
      ? `cp::OccurrenceCost cost(a, cp::OccurrenceCost::${metric});
    std::cout << cp::window_partition<long long>(n, k, cost${distinct ? ", nullptr, std::greater<long long>{}" : ""})`
      : "std::cout << cp::max_length_partition(a, k)";
    return {
      title: "CF " + task + " · " + title,
      task: "CF:" + task,
      names: metric
        ? ["window_partition", "occurrence_cost"]
        : ["max_length_partition"],
      note:
        "读入 n、k 和 n 个整数，恰分 k 个非空段。" +
        (distinct ? "不同数之和求最大，传入 greater。" : "求最小总费用。"),
      input: metric ? "5 2\n1 2 1 2 1" : "4 2\n6 1 7 4",
      out,
      main: `#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, k;
    if (!(std::cin >> n >> k)) return 1;
    std::vector<${metric ? "int" : "long long"}> a(n);
    for (auto &v : a) std::cin >> v;
    ${solve} << '\\n';
}`,
    };
  }
  const recipes = {
    windowDP: {
      title: "单调队列与滑动窗口 DP",
      names: ["ds/monotone_queue"],
      note: "从 0 出发，每步前进 1 或 2 格，求到达最后一格的最大得分。先查询再入队，防止自己转移到自己。",
      main: `#include <iostream>
int main() {
    int score[] = {0, -2, 5, -3, 4};
    cp::MonotoneQueue<int, std::greater<int>> q;
    q.push(0, 0);
    int dp = 0;
    for (int i = 1; i <= 4; ++i) {
        q.expire_before(i - 2);
        dp = q.best().value + score[i];
        q.push(i, dp);
    }
    std::cout << dp << '\\n';
}`,
      out: "9",
    },
    dpq: {
      task: "Q",
      title: "AtCoder DP Q · Flowers",
      names: ["ds/fenwick_monoid"],
      standard: 23,
      note: "高度在 1 到 n 之间，直接作为秩。zip 将高度和美丽度按位置成对遍历，不分配中间数组。",
      input: "5\n3 1 4 2 5\n9 4 3 6 1",
      out: "13",
      main: `#include <algorithm>
#include <iostream>
#include <ranges>

long long flowers(const std::vector<int> &h, const std::vector<int> &a) {
    constexpr auto best = [](long long x, long long y) { return std::max(x,y); };
    cp::FenwickMonoid<long long, best, [] { return 0LL; }> bit(h.size());
    for (auto [height, value] : std::views::zip(h,a)) {
        int i = height - 1;
        bit.apply(i, bit.prefix(i) + value);
    }
    return bit.prefix(h.size());
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> h(n), a(n);
    for (int &x : h) std::cin >> x;
    for (int &x : a) std::cin >> x;
    std::cout << flowers(h,a) << '\\n';
}`,
    },
    cf960f: {
      task: "CF:960F",
      title: "CF 960F · 按输入顺序的递增路径",
      names: ["ds/fenwick_monoid"],
      note: "每个顶点只维护所有入边的权值。先读入建坐标表，再按原顺序逐条松弛。自环也必须先查询再写入。",
      input: "3 5\n1 2 1\n2 2 1\n2 2 2\n2 3 3\n3 1 0",
      out: "3",
      main: `#include <algorithm>
#include <iostream>

struct Edge { int u, v, w; };

int pathwalks(int n, const std::vector<Edge> &edges) {
    std::vector<std::vector<int>> keys(n);
    for (auto [u,v,w] : edges) keys[v].push_back(w);
    constexpr auto best = [](int x, int y) { return std::max(x,y); };
    using PrefixMax = cp::FenwickMonoid<int, best, [] { return 0; }>;
    std::vector<PrefixMax> dp;
    dp.reserve(n);
    for (auto &xs : keys) {
        std::ranges::sort(xs);
        dp.emplace_back(xs.size());
    }
    auto rank = [&](int v, int w) {
        return int(std::ranges::lower_bound(keys[v],w) - keys[v].begin());
    };
    int ans = 0;
    for (auto [u,v,w] : edges) {
        int len = dp[u].prefix(rank(u,w)) + 1;
        dp[v].apply(rank(v,w),len);
        ans = std::max(ans,len);
    }
    return ans;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<Edge> edges(m);
    for (auto &[u,v,w] : edges) {
        std::cin >> u >> v >> w;
        --u; --v;
    }
    std::cout << pathwalks(n,edges) << '\\n';
}`,
    },
    cf1661f: {
      task: "CF:1661F",
      title: "CF 1661F · 最少增设传送点",
      names: ["threshold_allocation"],
      note: "每段长度 d 最多新增 d−1 个点。把必须节省的能量作为目标，按收益阈值求最少操作。原题保证把所有空位填满一定可行。",
      input: "2\n4 8\n15",
      out: "3",
      main: `#include <iostream>
#include <numeric>

using ll = long long;
ll energy(ll d, int parts) {
    ll q = d / parts, r = d % parts;
    return (parts-r)*q*q + r*(q+1)*(q+1);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, prev = 0;
    std::cin >> n;
    std::vector<int> cap(n);
    ll total = 0, m;
    for (int &c : cap) {
        int x;
        std::cin >> x;
        c = x - prev - 1;
        total += energy(c+1, 1);
        prev = x;
    }
    std::cin >> m;
    auto gain = [&](int i, int t) {
        int d = cap[i]+1;
        return energy(d,1) - energy(d,t+1);
    };
    auto x = cp::allocate_at_least(cap, total-m, gain);
    std::cout << std::accumulate(x->begin(), x->end(), 0LL) << '\\n';
}`,
    },
    cf4d: {
      task: "CF:4D",
      title: "CF 4D · 二维严格偏序链",
      names: ["strict_chain_2d"],
      note: "用成员指针指定两维坐标。过滤后保留输入编号，输出时通过 transform 视图映射回去。",
      input: "5 2 2\n2 8\n4 5\n3 3\n4 4\n6 6",
      out: "3\n3 4 5",
      main: `#include <iostream>

struct Envelope { int w, h, id; };

int main() {
    int n, w, h;
    std::cin >> n >> w >> h;
    std::vector<Envelope> a;
    for (int id : std::views::iota(1, n+1)) {
        int x, y;
        std::cin >> x >> y;
        if (w < x && h < y) a.push_back({x, y, id});
    }
    auto chain = cp::strict_chain_2d(a, &Envelope::w, &Envelope::h);
    std::cout << chain.size() << '\\n';
    auto ids = chain | std::views::transform([&](int i) { return a[i].id; });
    for (int id : ids) std::cout << id << ' ';
    if (!chain.empty()) std::cout << '\\n';
}`,
    },
    cf311b: {
      title: "CF 311B · 分批运输",
      task: "CF:311B",
      names: ["ds/monotone_cht"],
      note: "允许空批。每轮先插入空前缀，随后每次查询完才插入对应的上一层状态。",
      input: "3 4 2\n3 2\n3 3\n1 0\n2 10\n3 14",
      out: "4",
      main: `#include <algorithm>
#include <iostream>
#include <vector>

using ll = long long;

ll transport(std::vector<ll> t, int p) {
    int m = t.size();
    std::sort(t.begin(), t.end());
    std::vector<ll> dp(m+1, 1LL<<60);
    dp[0] = 0;
    while (p--) {
        cp::MonotoneCHT h;
        h.add_line(0, 0);
        ll sum = 0;
        for (int i = 1; i <= m; ++i) {
            sum += t[i-1];
            ll old = dp[i];
            dp[i] = i*t[i-1] - sum + h.pop_min(t[i-1]);
            if (old != (1LL<<60)) h.add_line(-i, old + sum);
        }
    }
    return dp[m];
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, p;
    std::cin >> n >> m >> p;
    std::vector<ll> d(n+1), t(m);
    for (int i = 2; i <= n; ++i) {
        std::cin >> d[i];
        d[i] += d[i-1];
    }
    for (ll &v : t) {
        int h;
        std::cin >> h >> v;
        v -= d[h];
    }
    std::cout << transport(t, p) << '\\n';
}`,
    },
    cf660f: {
      title: "CF 660F · 可清空的加权子段",
      task: "CF:660F",
      names: ["ds/line_container"],
      note: "动态凸包求最小值，将候选贡献整体取负。原题允许全部取消，初值为零。",
      input: "5\n-10 1 -2 4 -10",
      out: "9",
      main: `#include <algorithm>
#include <iostream>
#include <vector>

long long bowling(const std::vector<int> &a) {
    cp::LineContainer h;
    h.add_line(0, 0);
    long long s = 0, t = 0, ans = 0;
    for (int i = 1; i <= int(a.size()); ++i) {
        s += a[i-1];
        t += 1LL*i*a[i-1];
        ans = std::max(ans, t - (long long)h.get(s));
        h.add_line(i, t - i*s);
    }
    return ans;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int &x : a) std::cin >> x;
    std::cout << bowling(a) << '\\n';
}`,
    },
    cf1279f: {
      title: "CF 1279F · 等长窗口与 WQS",
      task: "CF:1279F",
      names: ["aliens"],
      note: "按字典序比较费用和窗口数。同费用优先少选，用非负罚金求至多 k 次的最优值。",
      input: "8 1 3\naAaAaAaA",
      out: "2",
      main: `#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int change_case(const std::string &s, int k, int len, bool upper) {
    int n = s.size();
    std::vector<std::pair<int,int>> dp(n+1);
    auto solve = [&](int price) {
        for (int i = 1; i <= n; ++i) {
            auto keep = dp[i-1], cover = dp[std::max(0,i-len)];
            keep.first += (s[i-1] <= 'Z') != upper;
            cover.first += price;
            ++cover.second;
            dp[i] = std::min(keep, cover);
        }
        return dp[n];
    };
    return cp::aliens(k, 0, len, solve);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, k, len;
    std::string s;
    std::cin >> n >> k >> len >> s;
    std::cout << std::min(change_case(s,k,len,true), change_case(s,k,len,false)) << '\\n';
}`,
    },
    cf750e: {
      title: "CF 750E · 子序列与删除代价",
      task: "CF:750E",
      names: ["deletion_step", "ds/tropical_matrix", "ds/segtree"],
      note: "使用 C++20。以已匹配 2017 的最长前缀为状态。匹配到 201 后不能再保留 6。区间乘积从状态 0 到 4 的费用就是答案。",
      input: "8 4\n20166766\n1 8\n1 6\n2 8\n1 4",
      out: "4\n2\n-1\n-1",
      main: `#include <iostream>
#include <string>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using M = cp::MinPlus<5,int>;
    int n,q;
    std::string s;
    std::cin >> n >> q >> s;
    std::vector<M::S> a;
    a.reserve(n);
    for (char c : s) {
        a.push_back(cp::deletion_step<5>([&](int i) {
            if (i>=3 && c=='6') return -1;
            return i+(i<4 && c=="2017"[i]);
        }));
    }
    cp::SegTree<M> tree(a);
    while (q--) {
        int l,r;
        std::cin >> l >> r;
        int ans = tree.prod(l-1,r)[0][4];
        std::cout << (ans==M::unreachable ? -1 : ans) << '\\n';
    }
}`,
    },
    cf1609e: {
      title: "CF 1609E · 动态禁用 abc",
      task: "CF:1609E",
      names: ["deletion_step", "ds/tropical_matrix", "ds/segtree"],
      note: "使用 C++20。每次更新改变一个叶子。若读入字符会前进，可以花 1 把它改成不会前进的字符。最终匹配进度只能为 0、1 或 2。",
      input: "4 3\nabbc\n2 c\n3 a\n2 b",
      out: "1\n0\n1",
      main: `#include <algorithm>
#include <iostream>
#include <string>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using M = cp::MinPlus<3,int>;
    int n,q;
    std::string s;
    std::cin >> n >> q >> s;
    auto leaf = [](char c) {
        return cp::deletion_step<3>([&](int i) {
            int j = i+(c=="abc"[i]);
            return j==3 ? -1 : j;
        });
    };
    std::vector<M::S> a;
    for (char c : s) a.push_back(leaf(c));
    cp::SegTree<M> tree(a);
    while (q--) {
        int i;
        char c;
        std::cin >> i >> c;
        tree.set(i-1,leaf(c));
        auto row = tree.all_prod()[0];
        std::cout << *std::min_element(row.begin(),row.end()) << '\\n';
    }
}`,
    },
    cf1252k: {
      title: "CF 1252K · 区间翻转与变换复合",
      task: "CF:1252K",
      names: ["linear2", "ds/lazy_segtree", "comb/modint"],
      note: "使用 C++20。两种字母对应两种线性变换，翻转字母等于同时交换输入和输出坐标。合并时右段矩阵左乘左段矩阵。",
      input: "3 3\nABA\n2 1 3 1 2\n1 1 2\n2 1 3 1 2",
      out: "8 5\n7 3",
      main: `#include <iostream>
#include <string>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using M = cp::ModInt<1000000007>;
    using A = cp::FlipProduct2<M>;
    int n,q;
    std::string s;
    std::cin >> n >> q >> s;
    std::vector<A::S> a;
    for (char c : s) a.push_back(A::S{1,c=='A',c=='B',1});
    cp::LazySegTree<A> tree(a);
    while (q--) {
        int op,l,r;
        std::cin >> op >> l >> r;
        if (op==1) tree.apply(l-1,r,true);
        else {
            int x,y;
            std::cin >> x >> y;
            auto [u,v] = tree.prod(l-1,r)({x,y});
            std::cout << u << ' ' << v << '\\n';
        }
    }
}`,
    },
    cf718c: {
      title: "CF 718C · 斐波那契区间平移",
      task: "CF:718C",
      names: ["linear2", "ds/lazy_segtree", "comb/modint"],
      note: "使用 C++20。把下标 a 变为列向量 (F(a),F(a+1))。区间下标加 x 等价于统一左乘递推矩阵的 x 次幂。",
      input: "3 3\n1 2 3\n2 1 3\n1 1 2 2\n2 1 3",
      out: "4\n7",
      main: `#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using M = cp::ModInt<1000000007>;
    using A = cp::LinearSum2<M>;
    A::F step{0,1,1,1};
    int n,q;
    std::cin >> n >> q;
    std::vector<A::S> a(n);
    for (auto &p : a) {
        int i;
        std::cin >> i;
        p = step.pow(i)({0,1});
    }
    cp::LazySegTree<A> tree(a);
    while (q--) {
        int op,l,r;
        std::cin >> op >> l >> r;
        if (op==1) {
            int x;
            std::cin >> x;
            tree.apply(l-1,r,step.pow(x));
        } else std::cout << tree.prod(l-1,r).first << '\\n';
    }
}`,
    },

    cf486e: {
      task: "CF:486E",
      title: "CF 486E · LIS 必选位置",
      names: ["lis_profile"],
      note: "kind 依次用 0、1、2 表示从未出现、可选和必选。题目要求输出 1、2、3，因此每项加一。",
      input: "5\n1 3 2 4 1",
      out: "32231",
      main: `#include <iostream>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (auto &v : a) std::cin >> v;
    auto p = cp::lis_profile(a);
    for (int type : p.kind) std::cout << type+1;
    std::cout << '\\n';
}`,
    },
    cf650d: {
      task: "CF:650D",
      title: "CF 650D · 独立替换与 LIS",
      names: ["lis_profile"],
      note: "每条询问以原数组为准。把输入下标转为 0 起始，批量传入替换位置和值，答案按询问顺序返回。",
      input: "4 3\n1 3 2 4\n1 6\n2 2\n3 5",
      out: "2\n3\n3",
      main: `#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (auto &v : a) std::cin >> v;
    std::vector<std::pair<int,int>> queries(q);
    for (auto &[i,x] : queries) {
        std::cin >> i >> x;
        --i;
    }
    auto p = cp::lis_profile(a,queries);
    for (int ans : p.answers) std::cout << ans << '\\n';
}`,
    },
    cf568e: {
      task: "CF:568E",
      title: "CF 568E · 填空最大化 LIS",
      names: ["fill_lis"],
      note: "每个候选元素至多使用一次。函数原地填满所有 −1，同时返回最优严格上升子序列的下标。原题只输出填好的数组。",
      input: "5\n1 -1 3 -1 5\n3\n2 4 9",
      out: "1 2 3 4 5",
      main: `#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    std::cin >> n;
    std::vector<int> a(n);
    for (int &v : a) std::cin >> v;
    std::cin >> m;
    std::vector<int> pool(m);
    for (int &v : pool) std::cin >> v;
    cp::fill_lis(a,std::move(pool),-1);
    for (int i=0; i<n; ++i)
        std::cout << a[i] << (i+1==n ? '\\n' : ' ');
}`,
    },
    cf10d: {
      task: "CF:10D",
      title: "CF 10D · 还原 LCIS",
      names: ["lcis"],
      note: "按返回的匹配下标对还原一个最长公共严格递增子序列。两序列允许有重复元素。",
      input: "5\n3 1 2 2 4\n4\n1 3 2 4",
      out: "3\n1 2 4",
      main: `#include <iostream>
int main() {
    int n,m;
    std::cin >> n;
    std::vector<int> a(n);
    for (auto &v : a) std::cin >> v;
    std::cin >> m;
    std::vector<int> b(m);
    for (auto &v : b) std::cin >> v;
    auto path = cp::lcis(a,b);
    std::cout << path.size() << '\\n';
    for (int i=0; i<int(path.size()); ++i)
        std::cout << (i ? " " : "") << a[path[i].first];
    std::cout << '\\n';
}`,
    },
    cf1525d: {
      task: "CF:1525D",
      title: "CF 1525D · 座位匹配",
      names: ["ordered_matching"],
      note: "分别记录有人和空座的位置，绝对距离满足不交叉交换性质。需要匹配方案时可在函数末尾传入 &columns。",
      input: "5\n1 0 0 1 0",
      out: "2",
      main: `#include <cstdlib>
#include <iostream>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> people, seats;
    for (int i=0,x; i<n; ++i) {
        std::cin >> x;
        (x ? people : seats).push_back(i);
    }
    auto ans = cp::ordered_matching<int>(people.size(),seats.size(),
        [&](int i,int j) { return std::abs(people[i]-seats[j]); });
    std::cout << *ans << '\\n';
}`,
    },

    dpu: {
      title: "AtCoder DP U · 集合划分",
      task: "U",
      names: ["partition"],
      note: "每个子集去掉最低位后，累加该成员与其他成员的配对收益。partition_max 求所有无序分组的最大值。需要还原时传入 &blocks，每个掩码代表一组。",
      input: "3\n0 7 -3\n7 0 2\n-3 2 0",
      out: "7",
      main: `#include <iostream>
int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> a(n,std::vector<int>(n));
    for (auto &row : a) for (auto &x : row) std::cin >> x;
    std::vector<long long> gain(1<<n);
    for (int s=1; s<(1<<n); ++s) {
        int i = __builtin_ctz(s), rest = s&(s-1);
        gain[s] = gain[rest];
        for (int t=rest; t; t&=t-1) gain[s] += a[i][__builtin_ctz(t)];
    }
    std::cout << cp::partition_max(gain).back() << '\\n';
}`,
    },

    cs2181: {
      title: "CSES 2181 · 骨牌覆盖",
      task: "cs:2181",
      names: ["domino", "comb/modint"],
      note: "读入矩形高和宽，模板沿较短的一边维护占用掩码。计数对 10⁹+7 取模。",
      input: "4 7",
      out: "781",
      main: `#include <iostream>
int main() {
    int h,w;
    std::cin >> h >> w;
    std::vector<std::string> board(h,std::string(w,'.'));
    std::cout << cp::domino_tilings<cp::ModInt<1000000007>>(board) << '\\n';
}`,
    },
    dpo: {
      title: "AtCoder DP O · 匹配计数",
      task: "O",
      names: ["permanent", "comb/modint"],
      note: "每行必须匹配一个不同的列。Gray 码顺序每次只增删一列，使用线性额外空间。将 permanent_ryser 换成 permanent 可对照标准状压版本。",
      input: "3\n1 1 0\n1 1 1\n0 1 1",
      out: "3",
      main: `#include <iostream>
int main() {
    int n;
    std::cin >> n;
    using M = cp::ModInt<1000000007>;
    std::vector<std::vector<M>> a(n,std::vector<M>(n));
    for (auto &row : a) for (auto &x : row) {
        int value;
        std::cin >> value;
        x = value;
    }
    std::cout << cp::permanent_ryser(a) << '\\n';
}`,
    },

    cf713c: {
      title: "CF 713C · 严格递增拟合",
      task: "CF:713C",
      names: ["isotonic_l1"],
      note: "整数序列先逐项减去下标，将严格递增变成非降。按绝对误差做保序回归，原序列的调整量不变。若要实际序列，给每个拟合结果加回下标。",
      input: "4\n4 4 4 4",
      out: "4",
      main: `#include <cstdlib>
#include <iostream>
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (int i=0; i<n; ++i) {
        std::cin >> a[i];
        a[i] -= i;
    }
    auto x = cp::isotonic_l1(a);
    long long ans = 0;
    for (int i=0; i<n; ++i) ans += std::abs(x[i]-a[i]);
    std::cout << ans << '\\n';
}`,
    },

    abc032d: {
      title: "ABC 032 D · 三种规模的背包",
      task: "abc032:D",
      names: ["mitm_knapsack", "knapsack", "value_knapsack"],
      note: "输入每行先价值后重量。少量物品按折半做，容量或总重量小则用普通背包，剩余情况由题设保证总价值小。样例中的重量和价值均较大。",
      input:
        "4 1000000000\n800000000 700000000\n900000000 500000000\n700000000 500000000\n500000000 300000000",
      out: "1600000000",
      main: `#include <iostream>
int main() {
    int n;
    long long W, sum = 0;
    std::cin >> n >> W;
    std::vector<std::pair<long long,int>> items(n);
    for (auto &[w,v] : items) {
        std::cin >> v >> w;
        sum += w;
    }
    W = std::min(W,sum);
    if (n <= 30) {
        std::vector<std::pair<long long,long long>> wide(items.begin(),items.end());
        std::cout << cp::mitm_knapsack(W,wide);
    } else if (W <= 200000) {
        cp::Knapsack<long long> bag{int(W)};
        for (auto [w,v] : items) bag.once(int(w),v);
        std::cout << bag.f[W];
    } else {
        std::cout << cp::value_knapsack(W,items);
    }
    std::cout << '\\n';
}`,
    },

    cf815c: {
      title: "CF 815C · 树上优惠券",
      task: "CF:815C",
      names: ["coupon_knapsack"],
      note: "第 i 件商品可原价购买，使用优惠券时必须满足父券依赖。按购买件数计算所有最低价格，再从大到小检查预算。",
      input: "4 7\n9 8\n5 3 1\n8 5 2\n4 1 1",
      out: "3",
      main: `#include <iostream>
int main() {
    int n;
    long long budget;
    std::cin >> n >> budget;
    std::vector<int> parent(n,-1);
    std::vector<long long> price(n), discount(n);
    for (int i=0; i<n; ++i) {
        std::cin >> price[i] >> discount[i];
        if (i) {
            std::cin >> parent[i];
            --parent[i];
        }
    }
    auto cost = cp::coupon_knapsack(parent,price,discount);
    while (n && cost[n]>budget) --n;
    std::cout << n << '\\n';
}`,
    },
    cf932f: {
      title: "CF 932F · 子树直线",
      task: "CF:932F",
      names: ["descendant_dp", "ds/line_container", "graph/tree/hld"],
      note: "从 cp_graph 取父数组与遍历顺序，cp_ds 的动态凸包负责插线和查询。叶子代价为零，内部节点只能跳到真后代。",
      input: "5\n2 -3 5 1 2\n1 -2 4 3 -1\n1 2\n1 3\n2 4\n2 5",
      out: "-13 -9 0 0 0",
      main: `#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using T = long long;
    int n;
    std::cin >> n;
    std::vector<T> a(n), b(n);
    for (auto &x : a) std::cin >> x;
    for (auto &x : b) std::cin >> x;
    cp::HLD tree(n);
    tree.read_tree();
    tree.work();
    auto dp = cp::descendant_dp<T,cp::LineContainer>(tree.par, tree.rev,
        [&](int v, const auto &h, bool empty) {
            return empty ? T(0) : T(h.get(a[v]));
        },
        [&](auto &h, int v, T cost) { h.add_line(b[v],cost); });
    for (int i=0; i<n; ++i)
        std::cout << dp[i] << (i+1==n ? '\\n' : ' ');
}`,
    },
    cf613d: {
      title: "CF 613D · 虚树断点",
      task: "CF:613D",
      names: ["virtual_separator", "graph/tree/hld"],
      note: "预处理一次重链剖分。每次只处理本次关键点和相邻 DFS 序关键点的 LCA。输出最少删点数，相邻关键点无法分离时输出 −1。",
      input: "5\n1 2\n2 3\n2 4\n4 5\n4\n3 1 3 5\n2 2 4\n1 3\n2 2 5",
      out: "1\n-1\n0\n1",
      main: `#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    std::cin >> n;
    cp::HLD tree(n);
    tree.read_tree();
    tree.work();
    std::cin >> q;
    while (q--) {
        int k;
        std::cin >> k;
        std::vector<int> keys(k);
        for (int &v : keys) {
            std::cin >> v;
            --v;
        }
        std::cout << cp::virtual_separator(tree,keys) << '\\n';
    }
}`,
    },
    cf1499f: {
      title: "CF 1499F · 森林直径",
      task: "CF:1499F",
      names: ["diameter_cuts", "comb/modint", "graph/tree/hld"],
      note: "用重链剖分的 DFS 序重编号，保证每个父编号都小于孩子。按保留深度统计，使用 cp_comb 的模整数。",
      input: "4 1\n1 4\n4 2\n2 3",
      out: "5",
      main: `#include <iostream>
int main() {
    int n,k;
    std::cin >> n >> k;
    cp::HLD tree(n);
    tree.read_tree();
    tree.work();
    std::vector<int> parent(n,-1);
    for (int i=1; i<n; ++i)
        parent[i] = tree.in[tree.par[tree.rev[i]]];
    std::cout << cp::diameter_cuts<cp::mint>(parent,k) << '\\n';
}`,
    },

    cf1175g: partitionExample("1175G", "最大值乘段长", null, "25"),
    cf868f: partitionExample("868F", "相等对数", "Pairs", "1"),
    cf833b: partitionExample("833B", "不同数", "Distinct", "4"),
    cf1527e: partitionExample("1527E", "首末跨度", "Span", "2"),
    cf321e: {
      title: "CF 321E · 分组费用",
      task: "CF:321E",
      names: ["monge_partition"],
      note: "对称 0/1 矩阵的正方形子矩阵之和为双倍费用。二维前缀和支持随机访问，适合 SMAWK。总时间 O(n² + kn)。",
      input: "3 2\n0 1 0\n1 0 1\n0 1 0",
      out: "1",
      main: `#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, k;
    if (!(std::cin >> n >> k)) return 1;
    std::vector<std::vector<int>> s(n+1, std::vector<int>(n+1));
    for (int i=1; i<=n; ++i) for (int j=1; j<=n; ++j) {
        char c;
        std::cin >> c;
        s[i][j] = s[i-1][j]+s[i][j-1]-s[i-1][j-1]+(c-'0');
    }
    auto cost = [&](int l, int r) {
        return s[r][r]-s[l][r]-s[r][l]+s[l][l];
    };
    std::cout << cp::monge_partition<int>(n,k,cost)/2 << '\\n';
}`,
    },
    merge: {
      title: "石子合并三种算法",
      names: ["interval_merge", "knuth", "hu_tucker"],
      note: "同一组非负石子，分别用三次方、平方和 O(n log n) 的算法求最优合并费用。Knuth 的区间右端点为闭端点，另外两份用前缀边界或直接传权重。",
      main: `#include <iostream>
int main() {
    std::vector<long long> a{1,3,2,6};
    std::vector<long long> s{0};
    for (auto x : a) s.push_back(s.back()+x);
    int n = a.size();
    auto slow = cp::interval_merge<long long>(n, [&](int l,int,int r) {
        return s[r]-s[l];
    });
    cp::Knuth<long long> mid(n, [&](int l,int r){ return s[r+1]-s[l]; });
    auto fast = cp::hu_tucker(a);
    if (slow != fast || mid.dp[0][n-1] != fast) return 1;
    std::cout << fast << '\\n';
}`,
      out: "22",
    },
    frontier: {
      title: "骨牌、单回路与指定端点路径",
      names: ["domino", "plug_cycle", "comb/modint"],
      note: "在 4×4 棋盘上分别统计多米诺覆盖、无向 Hamilton 回路，以及左上角到右上角的 Hamilton 路径。路径模式把已连接指定端点的插头标成自配对。",
      main: `#include <iostream>
int main() {
    std::vector<std::string> board(4,std::string(4,'.'));
    std::cout << cp::domino_tilings<cp::mint>(board) << ' '
              << cp::grid_cycles<cp::mint>(board) << ' '
              << cp::grid_hamilton_paths<cp::mint>(board,{0,0},{0,3}) << '\\n';
}`,
      out: "36 6 8",
    },
    digits: {
      title: "数位 DP 区间计数与求和",
      names: ["digit_dp", "comb/modint"],
      note: "统计 1 到 100 中包含数字 3 的整数及其和。状态 1 表示已见过 3。模板可直接替换为更长的十进制字符串。",
      main: `#include <iostream>
int main() {
    auto f = cp::digit_dp<cp::mint,true>("1","100",2,0,
        [](int s,int d){ return int(s || d==3); });
    std::cout << f[1].count << ' ' << f[1].sum << '\\n';
}`,
      out: "19 792",
    },
    lcs: {
      title: "DP 套 DP 与暴力核对",
      names: ["lcs_distribution", "string/sequence_dp"],
      note: "统计二元字母表上的长度为 4 的串与 ab 的 LCS 长度分布，再用逐串 LCS 核对所有桶。",
      main: `#include <iostream>
int main() {
    auto f = cp::lcs_distribution<int>("ab","ab",4);
    std::vector<int> check(3);
    for (int s = 0; s < 16; ++s) {
        std::string t(4,'a');
        for (int j=0; j<4; ++j) t[j] += s>>j&1;
        ++check[cp::lcs_length("ab",t)];
    }
    if (f != check) return 1;
    std::cout << f[0] << ' ' << f[1] << ' ' << f[2] << '\\n';
}`,
      out: "0 5 11",
    },

    offline: {
      title: "离线增删背包",
      names: ["rollback_knapsack", "ds/time_segment_tree"],
      note: "每件物品用半开时间区间登记。进入子树创建快照，首次修改才复制容量表，退出后恢复。三个时刻的最优价值依次为 4、11、7。",
      main: `#include <iostream>
int main() {
    cp::TimeSegmentTree<std::pair<int,int>> time(3);
    time.add(0, 2, {2, 4});
    time.add(1, 3, {3, 7});
    cp::RollbackKnapsack<int> bag(5);
    time.run(bag,
        [](auto &b, auto item) { b.once(item.first, item.second); },
        [](const auto &b, int t) { std::cout << b[5] << (t == 2 ? '\\n' : ' '); });
}`,
      out: "4 11 7",
    },
    frog: {
      title: "斜率优化交叉验证",
      names: ["larsch", "ds/monotone_cht"],
      note: "高度严格递增时，平方跳跃费用既满足 Monge 条件，也可拆成直线。用两种方法计算所有前缀并逐项校验。",
      main: `#include <iostream>
int main() {
    std::vector<long long> h{1, 3, 4, 8};
    auto dp = cp::larsch_dp<long long>(3, [&](int j, int i) {
        auto d = h[i] - h[j];
        return d*d + 4;
    });
    cp::MonotoneCHT hull;
    long long f = 0;
    for (int i = 0; i < 4; ++i) {
        auto x = h[i];
        if (i) f = hull.pop_min(x) + x*x + 4;
        if (f != dp[i]) return 1;
        hull.add_line(-2*x, f+x*x);
    }
    std::cout << f << '\\n';
}`,
      out: "33",
    },
    forest: {
      title: "多棵树的分组预算",
      names: ["knapsack", "graph/tree/connected_knapsack"],
      note: "每棵树可以不选，或选一个包含根的连通块。树内按大小求最优值，树间把每个大小作为同一组的一个选项。",
      main: `#include <iostream>
int main() {
    cp::Knapsack<long long> bag(3);
    for (auto weights : {std::vector<long long>{3,5,1}, {2,7,1}}) {
        cp::ConnectedKnapsack tree(3);
        tree.weight = weights;
        tree.add(0,1);
        tree.add(0,2);
        auto best = tree.work(3);
        std::vector<std::pair<int,long long>> choices;
        for (int i = 1; i <= 3; ++i) choices.emplace_back(i, best[i]);
        bag.group(choices);
    }
    std::cout << bag.f[3] << '\\n';
}`,
      out: "12",
    },
    avoid: {
      title: "AC 自动机与线性递推",
      names: ["string/aho_corasick", "comb/recurrence"],
      note: "统计长度为 50 且不含 aa 的二元串。自动机有 S 个状态，线性转移的递推阶数至多 S，用前 2S 项拟合并与逐层递推比较。结果对 998244353 取模。",
      main: `#include <iostream>
int main() {
    cp::AhoCorasick<2> ac;
    int bad = ac.insert("aa");
    ac.build();
    cp::FPS<> samples;
    for (int i = 0; i < 2*ac.size(); ++i)
        samples.push_back(ac.count_avoiding(i, {bad}, 998244353));
    auto rec = cp::LinearRecurrence<>::infer(samples);
    int ans = rec.nth(50).val();
    if (ans != ac.count_avoiding(50, {bad}, 998244353)) return 1;
    std::cout << ans << '\\n';
}`,
      out: "9216450",
    },
    reroot: {
      title: "换根与模计数",
      names: ["graph/tree/reroot", "comb/modint"],
      note: "对三点链的每个根，统计包含该点的连通点集数。每个邻接分支可独立选择接入或忽略，换根过程不需要模除法。",
      main: `#include <iostream>
int main() {
    cp::Reroot tree(3);
    tree.add(0,1);
    tree.add(1,2);
    using M = cp::mint;
    auto ans = tree.work(M(1),
        [](M a,M b) { return a*b; },
        [](M a,int) { return a; },
        [](M a,int,int,long long) { return a+M(1); });
    std::cout << ans[0] << ' ' << ans[1] << ' ' << ans[2] << '\\n';
}`,
      out: "3 4 3",
    },
  };
  return { sharedNames, locate, cpp20, standardFor, recipes, build, online };
})();
if (typeof module !== "undefined") module.exports = shared;
