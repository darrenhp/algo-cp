# GraphKit · cp_graph

面向 Codeforces 2100 → 3000 训练的 GNU C++20 图论模板库。当前有 42 个可独立粘贴的头文件，覆盖 8 个专题。

- **[在线网站](https://darrenhp.github.io/cp_graph/)**　[训练路线](https://darrenhp.github.io/cp_graph/#road) · [下载最新版](https://github.com/darrenhp/cp_graph/releases/latest)
- **[离线网站](docs/index.html)**　直接在浏览器打开本地文件即可。支持搜索、CF 参考分段、复制、下载、收藏和训练打卡。收藏与进度只存在当前浏览器，移动文件后可能需要重新记录。
- **[算法清单与训练路线](ROADMAP.md)**　从 800 到 3500 的专题索引。清单也列出尚未实现的方向，实际可用代码见 [snippets](snippets/)。
- **[测试](tests/random.cpp)**　示例取自网站目录，另有固定种子的随机对拍。

## 快速上手

模板页的“复制完整程序”会同时复制源码和带断言的 main，可直接编译运行。提交题目时需自行添加输入输出逻辑。

将需要的头文件完整粘贴到 main 前，或从仓库根目录包含对应文件。使用 GNU C++20，部分模板依赖 libstdc++。适合单个翻译单元的竞赛提交，部分第三方自由函数未声明 inline。

```cpp
#include "snippets/core/graph.hpp"
#include "snippets/tree/hld.hpp"
int main() {
    cp::Graph g(4);
    g.add(0, 1, 3);       // 无向边
    g.arc(1, 2, 5);       // 有向边
    auto p = g.dijkstra(0);
    assert(p.dist[2] == 8 && p.path(3).empty());

    cp::TreeSum t(3);     // 传入第二个参数 true 可切到边权模式
    t.add(0, 1);
    t.add(1, 2);
    t.work();
    t.apply_path(0, 2, 4);
    assert(t.prod_subtree(1) == 8);
}
```

- 自写模板放在 `cp` 命名空间。默认从 0 编号，区间左闭右开。树模板要求非空连通树，先建边再预处理。使用 1-based 输入时在读入处减一。
- `Graph` 提供统一边编号、邻接遍历、BFS、0-1 BFS、多源 Dijkstra、路径还原、拓扑排序和 Kruskal。专用结构保留自己的边类型和 API，使用时可直接复制模板页示例。
- `HLD::path` 按 u 到 v 的顺序调用回调，第三个参数表示该段需反向读取。`TreeSum` 用双树状数组实现区间加和，改权后不要重新调用 work。自定义非交换运算可在回调中接正反两个方向的线段树。
- `Reroot::work` 用前后缀排除儿子，合并运算须满足结合律并提供单位元。`TreeDist` 已封装加权距离和，使用 setWeight、add、work、ans。
- 递归版 SCC、Lowlink、流等在超长链上需注意栈空间。注意最短路 INF、总容量、费用乘积以及矩阵运算的整数范围。

## VS Code · Compro Snippet from File

在设置中将 `compro-snippet-from-file.snippetDirectory` 指向本仓库的 **snippets 绝对路径**。若已有常用目录，可把 snippets 复制到该目录下作为一个子目录，保留原设置。扩展只读取文件内容，各模板已展开本地依赖并加头文件保护。

```json
{
  "compro-snippet-from-file.snippetDirectory": "/Users/darrenhp/github.com/darrenhp/cp_graph/snippets",
  "compro-snippet-from-file.snippetExtensions": ["hpp"]
}
```

重新打开 VS Code，运行 `compro-snippet-from-file: Insert snippet`。在全局作用域插入，按文件名检索，如 `dynamic/link_cut.hpp`。不要在插入前定义 `#define int long long` 等会改写标准头的宏。

## 目录

| 专题 | 主要内容 |
| --- | --- |
| [core](snippets/core/) | Graph、带权并查集 |
| [paths](snippets/paths/) | 多策略最短路、过定点最小环、区间建图、k 短游走、差分约束与负环还原 |
| [tree](snippets/tree/) | 重链剖分、静态与动态虚树、换根、树上距离和、点分治、最近标记点、笛卡尔树、树上启发式合并 |
| [structure](snippets/structure/) | SCC、2-SAT、割点桥与双连通分量、圆方树、支配树、欧拉回路、三元环、函数图 |
| [dynamic](snippets/dynamic/) | LCT、动态最大权独立集 DP、离线动态连通性、增量桥、增量 SCC |
| [flow](snippets/flow/) | Dinic、HLPP、费用流、上下界、b-flow、次模图割、Stoer–Wagner、Gomory–Hu |
| [matching](snippets/matching/) | Hopcroft–Karp、带花树、矩形指派、DM 分解 |
| [optimization](snippets/optimization/) | 重构树、曼哈顿 MST 候选边、最小树形图、矩阵树、斯坦纳树、拟阵交、团、独立集 |

## 构建与测试

使用 Python 3.9+ 标准库和支持 C++20 的 GCC。macOS 上的系统 g++ 通常是 Apple Clang，本机可用 `CXX=g++-16`。网站生成无需 Node 或网络。

```sh
python3 tools/build.py                      # 生成 docs/index.html
CXX=g++-16 python3 tools/build.py --test     # 合并全部示例，并执行随机对拍
CXX=g++-16 python3 tools/build.py --standalone  # 另逐个构建并运行 46 份示例
```

修改源码后重新生成网站。新增文件时在 `web/catalog.txt` 添加一行，字段依次为文件名（不含扩展名）、中文名、英文名、建议分数、复杂度或算法说明、描述、注意事项、可运行的 main 函数体、练习题标识。字段用竖线分隔，示例内的逻辑或可写作 `or`。练习题标识可留空，多道题用英文逗号分隔。支持 Library Checker 问题名、`cf/786/B`、`luogu/P4719`、`at/abc220/abc220_f`、`cses/1160`、`aoj/GRL_2_B` 与 `yuki/1615`。参考分数是训练建议。

## 来源

基础接口参考 [hitonanode/cplib-cpp](https://hitonanode.github.io/cplib-cpp/)、[maspypy/library](https://maspypy.github.io/library/) 和本地 reroot、tree_dist、hld_with_seg 的使用习惯。拓展阅读见 [OI Wiki 图论](https://oi-wiki.org/graph/)。

带有 `hitonanode/cplib-cpp/` 注释的片段使用 [30eca5d](https://github.com/hitonanode/cplib-cpp/tree/30eca5de7eb8e520cd13d5d7fd23d9edaeebe60e) 的 MIT 授权代码。每份相关文件附带[许可证](LICENSE.hitonanode)。调整包括展开依赖、头文件保护、图割改用内嵌最大流、最小树形图增加可行标志，以及费用流在有负边的非 DAG 上使用 Bellman–Ford 初始化。上游注释中的验证链接对应上游版本。本仓库测试在本地运行，未逐题向在线评测提交。
