# 博弈论

[专题讲解](https://darrenhp.github.io/algo-cp/#/game) · [博弈实验室](https://darrenhp.github.io/algo-cp/#/lab/game) · [真题索引](https://darrenhp.github.io/algo-cp/#/game/problem-index)

## 从一道取石题开始

[入门与选题指南](https://darrenhp.github.io/algo-cp/#/game/overview) 用 4 颗石子解释终局规则怎样影响胜负，再按题目的走法、状态和计分方式选择模型。
[真题索引](https://darrenhp.github.io/algo-cp/#/game/problem-index) 可以按平台、专题和题号筛选，直接查看相关讲解和模板。

- [SG 函数](https://darrenhp.github.io/algo-cp/#/game/sg-algebra) 可以切换取石与拆堆规则，观察一步后继和 mex。
- [图上逆推](https://darrenhp.github.io/algo-cp/#/game/cat-and-mouse) 可以逐步出队，观察胜、负、平怎样确定。
- [零和矩阵](https://darrenhp.github.io/algo-cp/#/game/zero-sum-lp) 可以调整混合概率，比较对手选择不同列时的收益。

主讲解的分类、顺序和难度由 `categories.json` 维护。章节和示例在 `js/chapters-*.js`，图示在 `js/diagrams.js`，交互例子在 `js/experiments.js`，模板源码在 `../../include/game/`。
构建站点后用 `scripts/test_site.cjs` 检查阅读页交互与排版，用 `scripts/test_lessons.py` 检查 C++ 示例。

### I. ICG · SG 代数与图路径
- **01. 公平组合游戏与 SG 代数进阶**：阶梯 Nim 与树上推广、Take-and-Break 分裂（HNOI2007）、Anti-Nim（SJ 定理）、Strategy Stealing（Chomp!）。
- **02. Wythoff、Beatty 序列与 Fibonacci Nim**：Zeckendorf 分解、Rayleigh 定理、高精度 64-bit Wythoff 与 $k$-Wythoff。
- **03. 二分图博弈与多重路径博弈**：最大匹配必经点定理与 `maspypy::graph_path_game` 最大流残余网络模型。
- **04. 翻硬币游戏与 Nimber 域 $\mathbb{F}_{2^{64}}$**：Tartan 定理、Turning Corners、$O(1)$ Nim 积、逆元、开方与 $x^2+x=a$ 求根。
- **05. 删边博弈 Green Hackenbush**：Colon 原则与一般含环图 **Fusion Principle（Tarjan 边双缩环）**。
- **09. Moore $\text{Nim}_k$、Welter、点格棋与一般 Misère**：$(k+1)$ 进制平衡、Conway 跳子配对定理、Double-Cross 控制权与商幺半群。
- **10. Nimber 离散对数、SG 周期与 FWT 计数**：$\mathbb{F}_{2^{64}}^\times$ Pohlig–Hellman + BSGS + CRT、Octal Games 周期探测与 FWT 异或卷积。
- **14. 广义无偏完全体：Smith 有环、八进制、Misère 商与 Nimstring**：Take-and-Break 算术周期、Smith $\infty(S)$ 合成与 Plambeck–Siegel 反常商。

### II. 猫鼠追逐与有环追逃
- **07. 专题：猫鼠追逐与有环图逆推**：乘积状态图 $(m,c,t)$、三色逆推与平局环收敛、`end_turn` 最优步数、带权 Min-Max Dijkstra（ABC261 Ex）与弦图 Cops & Robbers。

### III. 超现实数与不平等博弈
- **06. 不平等博弈与超现实数（Partizan & Surreal）**：Conway $\{G^L \mid G^R\}$、Simplicity Rule、`DyadicRational`、`NumberAndStar` ($a+*b$)、温度与 $\omega$ 序数。
- **13. 热图、降温与原子权：Partizan 正则全书**：正则形式化简、Thermograph 热图轨迹、Cooling/Heating 与 All-Small 原子权。
- **19. 混合 Hackenbush、过热算子、Tartan 与 Sidling**：BRG 混合 Hackenbush、Overheating、Col/Snort、$n$ 维 Tartan、Fixed Loopy Sidling 与 Sylver Coinage。
- **21. 万级树上超现实数、超限括号串、Cutcake 与纸带 Col**：$N \le 10^5$ 蓝红树启发式归并、$u(v)w$ 三阶精算、Cutcake 位运算闭式与 Seating Couples。

### IV. 零和 · 一般和 · 合作理论与随机博弈
- **08. 零和矩阵博弈与线性规划**：Minimax 定理、支配消去与对偶单纯形法。
- **11. 随机期望博弈、非零和双矩阵与树形对抗 DP**：有环随机图高斯消元、Kuhn 树非零和归纳与双矩阵均衡。
- **15. 完全矩阵、行为策略与随机递归博弈（Ferguson II）**：原对偶向量抽取、$2\times n$ 下包络、Brown–Robinson、Kuhn 行为策略与 Shapley 随机压缩。
- **16. 一般和均衡、寡头、联盟核心 / Shapley 与谜题（Ferguson III–IV & WW IV）**：IESDS、混合 Nash、Cournot/Bertrand/Stackelberg、Core / Shapley / Nucleolus、Shannon 开关博弈与 DLX。
- **18. 序列型完美回忆博弈、Lemke–Howson、Everett 递归与连续扑克**：Sequence Form LP、Lemke–Howson 互补枢轴、Everett 零停止与 Uniform $[0,1]$ 扑克。
- **22. Timing 决斗、Colonel Blotto、相关均衡、议价与 Penney**：有声/静默决斗、Blotto、Aumann 相关均衡、Nash/Rubinstein 议价、ESS、Richman 竞价与 Penney 领数。

### V. 竞赛实战模型与原著终章
- **12. 去博弈化构造**：对称模仿、单调势能不变量与自适应交互对抗。
- **17. CF / AtCoder / 洛谷竞赛高阶实战模型全录**：Every-SG、CF455B、01-Trie 全局 MEX、AGC048D、P3210、P4363、Mousetrap、AGC045A、P2490 与多人对抗。
- **20. DP 套博弈与计数、Maker–Breaker 势能、线段树 Nim 与 Alpha–Beta**：博弈自动机矩阵快速幂、Erdős–Selfridge 势能、全位掩码 `SegTreeNim` 与 Zobrist Alpha–Beta。
- **23. 补图 DAG、层级 XOR、Nimber 矩阵与 Spencer 谎言 / $k$-警察追逃**：NC 15916、CF1149E、GDOI2022、AGC017D、HDU 6173、Ulam–Rényi Spencer、$k$-Cops 以及 CF/AtCoder/洛谷 11 题精解收官。
- **24. ONAG 复合微小数 · WW3 硬币棋盘 · Ferguson 终局**：Conjunctive / Continued / Selective、Tiny / Miny、Mock Turtles、Fox & Geese、Latin Square、TU / Shapley $\lambda$-Transfer NTU 与 All-In 终局。

## C++23 模板验证

从项目根目录执行以下命令。

```sh
g++ -std=c++23 -O2 -Iinclude/game topics/game/tests/test_all.cpp -o /tmp/test_all && /tmp/test_all
```
