# CP·GameTheory — 算法竞赛中高阶博弈论图谱与代码库

在线阅读与交互式实验室：**[https://darrenhp.github.io/cp_game/](https://darrenhp.github.io/cp_game/)**

## 收录专题（共 15 章，全章节附 SVG 图解与 C++20 模板）
- **00. 博弈论谱系与进阶路线**：全景分类决策树与 OI Wiki / hitonanode / maspypy / Codeforces / ONAG 文献对照。
- **01. 公平组合游戏与 SG 代数进阶**：阶梯 Nim 与树上推广、Take-and-Break 分裂（HNOI2007）、Anti-Nim（SJ 定理）、Strategy Stealing（Chomp!）。
- **02. Wythoff、Beatty 序列与 Fibonacci Nim**：Zeckendorf 分解、Rayleigh 定理、高精度 64-bit Wythoff 与 $k$-Wythoff。
- **03. 二分图博弈与多重路径博弈**：最大匹配必经点定理与 `maspypy::graph_path_game` 最大流残余网络模型。
- **04. 翻硬币游戏与 Nimber 域 $\mathbb{F}_{2^{64}}$**：Tartan 定理、Turning Corners、$O(1)$ Nim 积、逆元、开方与 $x^2+x=a$ 求根。
- **05. 删边博弈 Green Hackenbush**：Colon 原则与一般含环图 **Fusion Principle（Tarjan 边双缩环）**。
- **06. 不平等博弈与超现实数**：Conway $\{G^L \mid G^R\}$、Simplicity Rule、`DyadicRational`、`NumberAndStar` ($a+*b$)、Thermograph 温度、避数定理与 $\omega$ 序数。
- **07. 专题：猫鼠追逐与有环图逆推**：乘积状态图 $(m,c,t)$、三色逆推与平局环收敛、`end_turn` 最优步数、带权 Min-Max Dijkstra（ABC261 Ex）与弦图 Cops & Robbers。
- **08. 零和矩阵博弈与线性规划**：Minimax 定理、下包络线求解与对偶单纯形法。
- **09. Moore $\text{Nim}_k$、Welter、点格棋与一般 Misère**：$(k+1)$ 进制平衡、Conway 跳子配对定理、Double-Cross 控制权与商幺半群。
- **10. Nimber 离散对数、SG 周期与 FWT 计数**：$\mathbb{F}_{2^{64}}^\times$ Pohlig–Hellman + BSGS + CRT、Octal Games 周期探测与 FWT 异或卷积。
- **11. 随机期望博弈、非零和双矩阵与树形对抗 DP**：有环随机图高斯消元、Kuhn 树非零和归纳与连续扑克无差异原理。
- **12. 去博弈化构造**：对称模仿、单调势能不变量与自适应交互对抗。
- **13. 交互式实验室**：猫鼠自动逆推沙盒、Nimber $\mathbb{F}_{2^{64}}$ 运算器、超现实数 Hackenbush 交互树、SG 周期与 Moore $\text{Nim}_k$ 验证器。
- **14. C++20 模板库总览**：完整 ACL / hitonanode 风格可编译头文件清单。

## C++20 头文件验证（ACL / hitonanode 风格）

```bash
clang++ -std=c++20 -O2 -Wall -Wextra -Werror cpp/test_all.cpp -o /tmp/test_all && /tmp/test_all
```
