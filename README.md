# CP·GameTheory — 算法竞赛中高阶博弈论图谱与代码库

在线阅读与交互式实验室：**[https://darrenhp.github.io/cp_game/](https://darrenhp.github.io/cp_game/)**

## 收录专题
- **01. 公平组合游戏与 SG 代数进阶**：阶梯 Nim 与树上推广、Take-and-Break 分裂（HNOI2007）、Anti-Nim（SJ 定理）、Strategy Stealing（Chomp!）。
- **02. Wythoff、Beatty 序列与 Fibonacci Nim**：Zeckendorf 分解、Rayleigh 定理、高精度 64-bit Wythoff 与 $k$-Wythoff。
- **03. 二分图博弈与多重路径博弈**：最大匹配必经点定理与 `maspypy::graph_path_game` 最大流残余网络模型。
- **04. 翻硬币游戏与 Nimber 域 $\mathbb{F}_{2^{64}}$**：Tartan 定理、Turning Corners、$O(1)$ Nim 积、逆元、开方与 $x^2+x=a$ 求根。
- **05. 删边博弈 Green Hackenbush**：Colon 原则与一般含环图 **Fusion Principle（Tarjan 边双缩环）**。
- **06. 不平等博弈与超现实数**：Conway $\{G^L \mid G^R\}$、Simplicity Rule、`DyadicRational`、`NumberAndStar` ($a+*b$)、Switches 温度理论与 $\omega$ 序数。
- **07. 专题：猫鼠追逐与有环图逆推**：乘积状态图 $(m,c,t)$、三色逆推与平局环收敛、`end_turn` 最优步数、带权 Min-Max Dijkstra（ABC261 Ex）与弦图 Cops & Robbers。
- **08. 零和矩阵博弈与线性规划**：Minimax 定理与对偶单纯形法求解。
- **09. 交互式实验室**：猫鼠追逐逆推模拟器、$\mathbb{F}_{2^{64}}$ 运算器、$\{L \mid R\}$ 与 Hackenbush 交互树。

## C++20 头文件验证（ACL / hitonanode 风格）

```bash
clang++ -std=c++20 -O2 -Wall -Wextra cpp/test_all.cpp -o /tmp/test_all && /tmp/test_all
```
