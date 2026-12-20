import { renderCodeBlock } from "./utils.js";
import { DIAGRAMS } from "./diagrams.js";
import { renderProblemMatrixHtml } from "./lab-play-problems.js";

export const ULTIMATE_CHAPTERS = [
  {
    id: "sequence-lemke-everett",
    num: "18",
    title: "序列型完美回忆博弈、Lemke–Howson、Everett 递归与连续扑克",
    badge: "Ferguson I–IV 终极数学核",
    summary: "Koller–Megiddo–von Stengel 序列型（Sequence Form）多阶段扩展树线性规划、Lemke–Howson 双矩阵互补枢轴求 Nash、可逆/对角/三角/对称轨道矩阵速算、Everett 零停止递归博弈与 Uniform[0,1] 连续扑克。",
    keywords: ["Sequence Form", "Realization Plan", "Lemke-Howson", "Everett", "递归博弈", "连续扑克", "la relance", "对称群约简", "Ferguson"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">终极 DLC · Ferguson Part II &amp; III 完整代数解析</span>
        <span class="badge">对应模板：<code>cpp/sequence_lemke_recursive.hpp</code></span>
      </div>
      <h1 id="main-heading" tabindex="-1">序列型完美回忆博弈、Lemke–Howson、Everett 递归与连续扑克</h1>
      <p>
        当博弈树从单步信息集扩展到多回合序贯决策（如完整 Kuhn 扑克、Check–Raise–Fold 多轮加注树），直接枚举纯策略会引起指数级组合爆炸（$|\\Sigma_i| = \\prod_{h \\in H_i} |A_h|$）；面对非对称高维双矩阵博弈时，常规支撑集枚举也将因 $2^{m+n}$ 失效。本章补全 <em>Thomas S. Ferguson《Game Theory》</em> 的全部高阶求解引擎：<strong>序列型实现计划线性规划、Lemke–Howson 互补枢轴算法、四类矩阵特解、Everett 无贴现递归博弈</strong>以及<strong>连续 $[0,1]$ 扑克阈值模型</strong>。
      </p>

      ${DIAGRAMS.sequenceAndLoopyPartizan()}

      <h2>18.1 序列型扩展博弈与完美回忆（Sequence Form &amp; Perfect Recall）</h2>
      <div class="callout theorem">
        <div class="callout-title">Koller–Megiddo–von Stengel 实现计划等价定理</div>
        <p>
          设玩家在满足<strong>完美回忆（Perfect Recall）</strong>的扩展博弈树上行动：任何信息集 $h$ 的历史父动作序列 $\\sigma_{\\text{par}(h)}$ 唯一确定。定义每个序列 $\\sigma = (h, a)$ 的<strong>实现概率</strong> $x(\\sigma) = \\prod_{(h',a') \\preceq \\sigma} b_1(h', a')$（空序列 $x(\\emptyset)=1$），则可行实现计划 $x \\ge 0$ 由极其稀疏的网络流守恒方程刻画：
          $$E x = e,\\qquad F y = f,\\qquad e=(1,0,\\dots,0)^\\top$$
          每经过信息集 $h$ 只需一条等式 $\\sum_{a \\in A_h} x(h, a) - x(\\operatorname{par}(h)) = 0$。于是零和极大极小值化为紧凑的原对偶线性规划：
          $$\\min_{y \\ge 0,\\, p}\\ e^\\top p \\quad \\text{s.t. } E^\\top p - A_{\\text{seq}} y \\ge 0,\\ F y = f$$
          规模仅线性于博弈树节点数，求解后直接用 $b(h, a) = x(h, a) / x(\\operatorname{par}(h))$ 还原两方全部行为策略！
        </p>
      </div>

      <h2>18.2 互补枢轴：Lemke–Howson 一般双矩阵 Nash 算法</h2>
      <p>
        不同于时间复杂度 $O(\\binom{m+n}{n})$ 的支撑集枚举，<strong>Lemke–Howson 算法</strong>直接在双矩阵 $(A, B)$ 的最佳反应多面体 $P \\times Q$ 上沿互补条件 $x_i (r_i) = 0$、$y_j (s_j) = 0$（松弛对偶不等式）游走：
      </p>
      <ul>
        <li>选定初始放弃标签 $k_0 \\in \\{0, \\dots, m+n-1\\}$ 离开全零顶点，开启几乎互补路径（Almost-Completely Labeled Path）；</li>
        <li>每步用带<strong>字典序微扰（Lexicographic Ratio Test）</strong>的单纯形转轴替换重复标签，确保即使在高度退化对称博弈中也严格有限步停止；</li>
        <li>若某标签启动恰好碰壁，自动在 $k_0 = 0 \\dots m+n-1$ 间重选起点，最终必精确返回一组混合策略 Nash 均衡 $(p^*, q^*)$。</li>
      </ul>

      <h2>18.3 特殊零和矩阵的闭式解与对称群约简</h2>
      <div class="table-wrap">
        <table>
          <caption>表 18.1：Ferguson Part II.2–II.3 特型零和矩阵速算表</caption>
        <thead>
          <tr>
            <th scope="col">矩阵特征</th>
            <th scope="col">充要结构 / 闭式公式</th>
            <th scope="col">复杂度与退化兜底</th>
          </tr>
        </thead>
        <tbody>
          <tr>
            <td>全混合可逆方阵 ($A$ 非奇异)</td>
            <td>$V = (\\mathbf{1}^\\top A^{-1} \\mathbf{1})^{-1}$，$p^\\top = V\\mathbf{1}^\\top A^{-1}$，$q = V A^{-1}\\mathbf{1}$</td>
            <td>$O(n^3)$；若 $p, q$ 出现负分量回退 Simplex</td>
          </tr>
          <tr>
            <td>对角矩阵 $A = \\operatorname{diag}(d_0, \\dots, d_{n-1})$</td>
            <td>若全同号：$V = (\\sum 1/d_i)^{-1}$，$p_i = q_i = V/d_i$；异号或含 $0$ 则 Saddle = $0$</td>
            <td>严格 $O(n)$ 闭式解</td>
          </tr>
          <tr>
            <td>上 / 下三角矩阵 $A$</td>
            <td>前后向替代解 $A^\\top p = V\\mathbf{1}$ 与 $A q = V\\mathbf{1}$ 检验非负支持集</td>
            <td>$O(n^2)$ 快速解析</td>
          </tr>
          <tr>
            <td>群对称轨道 $(G \\curvearrowright R \\times C)$</td>
            <td>将行列对称轨道平均坍缩为小矩阵 $\\bar{A}_{uv}$，求解后再等权拉升至不变混合策略</td>
            <td>指数降维 $+\\ O(|O_1|^2 |O_2|)$</td>
          </tr>
        </tbody>
        </table>
      </div>

      <h2>18.4 Everett 无贴现递归博弈与 Continuous Uniform[0,1] 扑克</h2>
      <ul>
        <li><strong>Everett Recursive Matrix Games（Ferguson II.6.3）</strong>：当状态转移概率之和 $\\sum_{s'} P_{k,i,j,s'} \\le 1$ 且无限循环停滞收益严格为 $0$（<strong>无压缩因子 $\\beta &lt; 1$</strong>）时，标准值迭代可能震荡或收敛到错误不动点。正确做法是将值向量分解为正部 $w \\ge 0$ 与负部 $u \\le 0$ 交替求极值不动点 $w = \\max(0, T(w+u))$、$u = \\min(0, T(w+u))$，辅以线性跳步 $(I-P)v = r$ 与 Hoffman–Karp 高贴现同伦抽出驻定 $\\varepsilon$-最优混合策略 $(p^\\varepsilon, q^\\varepsilon)$。</li>
        <li><strong>连续扑克模型（Ferguson II.7.5）</strong>：手牌 $X, Y \\sim \\operatorname{Uniform}[0,1]$、底池 $2$、加注额 $\\beta &gt; 0$：
          <ul>
            <li><em>la relance</em>（P1 弃牌或下注 $\\beta$）：P2 跟注阈值 $b = \\frac{\\beta}{\\beta+2}$，P1 诈唬区间 $[0, b - b^2]$、价值区间 $[b, 1]$，博弈值 $V = -b^2$。</li>
            <li><em>Check-or-Bet Poker</em>（P1 可选择过牌摊牌）：$a = \\frac{\\beta}{(\\beta+1)(\\beta+4)}$，$b = \\frac{\\beta(\\beta+3)}{(\\beta+1)(\\beta+4)}$，$c = \\frac{1+b}{2}$，博弈值 $V = a$。</li>
            <li>一般无闭式连加注树（如 <em>Check–Raise–Fold</em>）：离散化为 $N$ 个手牌区间，由 <code>ContinuousPokerDiscretized</code> 构建序列型树并验证最劣可剥削度（Exploitability）趋近 $0$！</li>
          </ul>
        </li>
      </ul>

      ${renderCodeBlock("cpp/sequence_lemke_recursive.hpp（核心接口：SequenceForm · Lemke-Howson · Everett · Poker）", `#pragma once
#include "zero_sum_complete.hpp"
#include "general_sum_coalitional.hpp"

namespace cp {
// 1. SequenceFormGame: add_terminal / add_chance / add_decision -> solve(root)
// 2. lemke_howson_nash(A, B): complementary pivoting with lex perturbation across 0..m+n-1
// 3. solve_nonsingular_matrix_game / solve_diagonal_matrix_game / solve_triangular_game
// 4. reduce_by_symmetry_orbits / solve_by_symmetry_orbits
// 5. EverettRecursiveGame::solve(eps = 1e-4) -> EverettSolution { values, eps_optimal_p, eps_optimal_q }
// 6. solve_uniform_poker_check_bet(beta) / solve_uniform_poker_check_or_bet(beta) / ContinuousPokerDiscretized
}`)}
      <p>
        <button type="button" class="code-modal-trigger" data-cpp="cpp/sequence_lemke_recursive.hpp">查看完整 C++20 实现（sequence_lemke_recursive.hpp · 1575 行）</button>
      </p>
    `
  },

  {
    id: "mixed-hackenbush-tartan-loopy",
    num: "19",
    title: "混合 Hackenbush、过热算子、Tartan 翻币、Col/Snort 与有环 Sidling/Sylver",
    badge: "Winning Ways 全卷核心遗珠",
    summary: "Blue-Red-Green 混合 Hackenbush 与 Berlekamp 字符串法则、Conway 过热（Overheating）、地图着色 Col 与阻隔放置 Snort、n 维 Tartan 多维翻币、Fixed Loopy Sidling 不动点、Sylver Coinage Frobenius 残洞 DP、Misère Welter 算盘策略、Epstein 方阵取石、Brussels Sprouts 欧拉定数与经典 Hare and Hounds。",
    keywords: ["Mixed Hackenbush", "Berlekamp", "Overheating", "Col", "Snort", "Tartan", "Turning Corners", "Sidling", "Sylver Coinage", "Misere Welter", "Abacus", "Epstein", "Brussels Sprouts", "Hare and Hounds"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">终极 DLC · Winning Ways Vol. 1–4 完全覆盖</span>
        <span class="badge">对应模板：<code>cpp/loopy_partizan_tartan_hackenbush.hpp</code></span>
      </div>
      <h1 id="main-heading" tabindex="-1">混合 Hackenbush、过热算子、Tartan 翻币、Col/Snort 与有环 Sidling/Sylver</h1>
      <p>
        本专题将 <em>Winning Ways for Your Mathematical Plays</em> 全四卷中最具威力的理论宝石全面代码化——从可任意混色带环的 <strong>Blue–Red–Green Hackenbush</strong>，到热力变换中的<strong>过热（Overheating）</strong>、图上对偶游戏 <strong>Col / Snort</strong>、一般 $d$ 维 <strong>Tartan 翻币乘积</strong>、有环不平等博弈的 <strong>Sidling 上下界不动点</strong>，以及第 15–22 章的 <strong>Sylver Coinage、反常算盘 Welter、Epstein、Brussels Sprouts 与军棋狼追羊（Hare and Hounds）</strong>。
      </p>

      ${DIAGRAMS.mixedHackenbushAndTartan()}

      <h2>19.1 混合 Hackenbush、Berlekamp 串法则与 Conway Overheating</h2>
      <ul>
        <li><strong>Blue–Red–Green 完整图求解</strong>：<code>MixedHackenbush</code> 支持蓝边（仅 Left）、红边（仅 Right）与绿边（双方均可砍），每一步先清理未接地的浮空子图，再按非接地节点连通分量拆分为不相交和 $H_1 + \\dots + H_k$，直接送入 <code>PartizanArena</code> 计算精确正则博弈值（含二进分数、$*$、$\\uparrow$ 等复杂超现实组合）。</li>
        <li><strong>Berlekamp 蓝红绳（<code>L/R String Rule</code>）$O(|s|)$ 直算公式</strong>：对扎根于地面的单链蓝红序列 $s_0 s_1 \\dots s_{n-1}$，设首段同色长度为 $k$、符号为 $\\sigma_0 \\in \\{+1,-1\\}$。若全串同色则值为 $\\sigma_0 k$；否则首个异色转换处 $s_k$ 充当二进制小数点：
          $$v(s) = \\sigma_0 (k - 1 + \\tfrac{1}{2}) + \\sum_{i = k+1}^{n-1} \\operatorname{sgn}(s_i) \\cdot 2^{-(i - k + 1)}$$</li>
        <li><strong>过热算子 $\\int_s^X G$（Conway Overheating）</strong>：与有条件保留数字的 Heating 不同，Overheating 将整型数值映射为 $n \\cdot s$（保证线性可加性 $\\int_s^X (A+B) = \\int_s^X A + \\int_s^X B$），对非整型博弈无条件递归扩张：
          $$\\int_s^X G = \\left\\{ X + \\int_s^X G^L \\;\\middle|\\; -X + \\int_s^X G^R \\right\\}$$
          例如以 $X=1, s=2$ 过热：$* \\mapsto \\pm 1$，$\\frac{1}{2} \\mapsto 1 + *$，$\\uparrow \\mapsto \\{1 \\mid 0, -2\\}$。</li>
      </ul>

      <h2>19.2 地图博弈 Col &amp; Snort 与多维 Tartan 翻币定理</h2>
      <ul>
        <li><strong>Col vs Snort（位掩码 <code>(can_L, can_R)</code> 精密剪枝）</strong>：两者都在无向图上交替染蓝/红空点，但物理规则完全对立。用一对 $30$-bit 掩码即可无损表示任意局面的剩余合法位置（连通分量自然独立求和）：
          <ul>
            <li><strong>Col</strong>（相邻不能同色）：己方染 $u$ 后只清除邻居的己方合法位；Conway 定理证明 Col 所有局面全为冷数或其与 $*$ 之和（温度极小）。</li>
            <li><strong>Snort</strong>（相邻不能异色）：己方染 $u$ 后清除邻居的<strong>对方合法位</strong>，等价于强领地圈地，轻易诞生高温开关如 $K_3 \\to \\pm 2$。</li>
          </ul>
        </li>
        <li><strong>Tartan 定理与 Turning Corners</strong>：$d$ 维网格上以 $1$-格 $(x_1,\\dots,x_d)$ 为最大角点翻转整个长方体 $2^d$ 个角点的硬币翻转博弈，其单个正面格子的 SG 值严格等于所有 $0$-基坐标的 <strong>Nimber 域连乘</strong>：
          $$g(x_1,\\dots,x_d) = x_1 \\otimes x_2 \\otimes \\dots \\otimes x_d \\in \\mathbb{F}_{2^{64}}$$
          若二维 Turning Corners 总和 $X \\neq 0$，利用分配律 $(r_1 \\oplus r_0) \\otimes (c_1 \\oplus c_0) = X$ 并结合逆元 $d_c = X \\otimes (r_1 \\oplus r_0)^{-1}$ 即可高速定位必胜 $4$-角矩形。</li>
      </ul>

      <h2>19.3 有环固定博弈 Sidling、Sylver、Misère Welter、Epstein、Brussels 与军棋追逃</h2>
      <div class="table-wrap">
        <table>
          <caption>表 19.1：Winning Ways 卷 3–4 经典非标准与反常/拓扑/追逃模型</caption>
        <thead>
          <tr>
            <th scope="col">课题 / 模型</th>
            <th scope="col">核心定理 / 求解引擎</th>
            <th scope="col">复杂度 / 输出验证</th>
          </tr>
        </thead>
        <tbody>
          <tr>
            <td>有环 Partizan 与 Sidling 定理</td>
            <td>分平局退化 <code>solve_draw_loopy</code>（最小不动点抓有限必胜）与 <code>solve_sidling</code>（On-side 最大不动点 / Off-side 最小不动点 + 图直和 $G_1+G_2$）</td>
            <td>$O(|V|(|L|+|R|))$；精准区分 <code>on/off/dud/{0|dud}</code></td>
          </tr>
          <tr>
            <td>Sylver Coinage（非负线性组合闭洞）</td>
            <td>一旦出现互质对 $(a, b)$，同余最短路算全部分母洞集 $H \\subset [2, F]$，状压闭包 DP 找出逼对手说出 $1$ 的必胜数</td>
            <td>互质剩余洞 $|H| \\le 62$ 状态压缩实测</td>
          </tr>
          <tr>
            <td>Misère Welter 算盘（Abacus）策略</td>
            <td>所有 $a_i &lt; 2k$ 且在互补对 $\\{x, 2k-1-x\\}$ 各占一席的局面为温顺 <strong>Fickle Abacus</strong>；非 Abacus 局面按正常 64-bit 低位同余剪枝反演取零，唯即将落入 Abacus 时改走 <code>Abacus(1)</code></td>
            <td>正常 $O(64 k^2)$，反常 <code>C(10,4)</code> 对拍全对</td>
          </tr>
          <tr>
            <td>Epstein 平方加减（Put-or-Take-a-Square）</td>
            <td>每次须加或减 $\\lfloor\\sqrt{n}\\rfloor^2$；三值有界逆推识别 $P=\\{0,5,20,29,45,80,\\dots\\}$ 与绝对闭环平局 $\\{2,3,7,8,12,\\dots\\}$</td>
            <td>三值有界逆推 $+\\ $溢出反可达判定</td>
          </tr>
          <tr>
            <td>Brussels Sprouts 拓扑图论定数</td>
            <td>由球面欧拉公式 $V - E + F = 2$，无论如何连线，含 $n$ 个十字的游戏<strong>恒在恰好 $5n - 2$ 步结束</strong>；Normal $n$ 奇胜、Misère $n$ 偶胜</td>
            <td>严格 $O(1)$</td>
          </tr>
          <tr>
            <td>Hare and Hounds 军棋追逃（$11$ 点盘）</td>
            <td>$165 \\times 11 \\times 2$ 全状态空间精确倒推 BFS：三猎犬先手必能有限步围困狡兔，输出最优步数与每步走法</td>
            <td>精确全状态空间 $2640$ 有效节点逆推</td>
          </tr>
        </tbody>
        </table>
      </div>

      ${renderCodeBlock("cpp/loopy_partizan_tartan_hackenbush.hpp（核心骨架：MixedHackenbush · Sidling · Welter · HareAndHounds）", `#pragma once
#include "nimber.hpp"
#include "partizan_thermograph.hpp"

namespace cp {
// 1. MixedHackenbush & berlekamp_lr_string(s)
// 2. overheat(arena, g, X, s): Conway Overheating maintaining integer linearity
// 3. build_col_game / build_snort_game via dual (can_L, can_R) bitmasks & component split
// 4. tartan_nim_value(coords), turning_corners_sg, turning_corners_winning_move
// 5. LoopyPartizanSolver::solve_draw_loopy / solve_sidling / solve_sum_draw_loopy
// 6. SylverCoinageSolver::solve_from_moves(moves)
// 7. welter_function, welter_find_move_to (62-bit LSB pruning), welter_winning_move(pos, misere)
// 8. epstein_put_take_square, brussels_sprouts_first_wins, HareAndHoundsSolver
}`)}
      <p>
        <button type="button" class="code-modal-trigger" data-cpp="cpp/loopy_partizan_tartan_hackenbush.hpp">查看完整 C++20 实现（loopy_partizan_tartan_hackenbush.hpp · 1101 行）</button>
      </p>
    `
  },

  {
    id: "cp-ultimate-dp-positional",
    num: "20",
    title: "DP 套博弈与计数、Maker–Breaker 势能法、数据结构 Nim 与 Alpha–Beta 搜索",
    badge: "现代高阶算法竞赛前沿",
    summary: "DP-of-Games 博弈自动机压缩计数与矩阵快速幂加速、Erdős–Selfridge 势能与不交配对 Maker–Breaker 位置博弈、ACL 风格全位掩码懒标记线段树 Nim O(log N) 找必胜步、个体/共享 Pass Nim 精确分类，以及带 Zobrist 置换表与迭代加深的泛化 Alpha–Beta 搜索。",
    keywords: ["DP套博弈", "DP of Games", "Maker-Breaker", "Erdos-Selfridge", "势能法", "线段树 Nim", "Lazy SegTree", "Pass Nim", "Alpha-Beta", "Zobrist"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">终极 DLC · CF / AtCoder / 洛谷前沿工具箱</span>
        <span class="badge">对应模板：<code>cpp/cp_ultimate_ext.hpp</code></span>
      </div>
      <h1 id="main-heading" tabindex="-1">DP 套博弈与计数、Maker–Breaker 势能法、数据结构 Nim 与 Alpha–Beta 搜索</h1>
      <p>
        面对近年 Codeforces Div1、AtCoder Grand Contest (AGC) 与全国省选的顶级博弈压轴题，胜负判定往往只是外层计数、图结构位置抢占或在线区间动态修改的冰山一角。本章汇集四大高阶实战工程范式：<strong>DP 套博弈状态自动机压缩计数</strong>、<strong>Erdős–Selfridge 位置博弈势能法</strong>、<strong>数据结构维护 Nim 异或与 $O(\\log N)$ 检索</strong>（以及两类允许空过 Pass Nim 结论），与通用<strong>极大极小 Alpha–Beta 迭代加深搜索器</strong>。
      </p>

      ${DIAGRAMS.dpOfGamesAndMakerBreaker()}

      <h2>20.1 DP 套博弈（DP of Games）：自动机最小化 + 矩阵快速幂计数</h2>
      <p>
        当题面要求“统计有多少个长度为 $N$ 的合法序列/棋盘，使得两玩家在上进行最优博弈后先手必胜（如 <code>dp_of_games_ab_dot</code>：串字符取自 $\\{\\text{A}, \\text{B}, .\\}$ 的不平等 $1\\text{-or-}2$ 步切分游戏）”时：
      </p>
      <ol>
        <li>先把内层博弈的最优胜负递推（例如 $(w_L[i], w_R[i])$）抽象成一个只依赖窗口上下文的有限转移状态 $s$；</li>
        <li>用 <code>DPofGamesCounter</code> 从边界状态做 BFS，只展开真正可达的有效内层 DP 状态集合 $Q$（在 <code>ab_dot</code> 中全空间实际极小、远小于表面组合）；</li>
        <li>小 $N$ 直接执行 $O(N |Q| \\Sigma)$ 线性 DP，超大 $N \\le 10^{18}$ 自动构造 $|Q| \\times |Q|$ 转移矩阵用 $O(|Q|^3 \\log N)$ 快速幂一举求出。</li>
      </ol>

      <h2>20.2 位置博弈与 Maker–Breaker：Erdős–Selfridge 势能法 &amp; 完美配对</h2>
      <div class="callout theorem">
        <div class="callout-title">Erdős–Selfridge 势能不减防线与在线构造</div>
        <p>
          给定超图 $(V, \\mathcal{F})$，Maker 企图占满某一条超边 $S \\in \\mathcal{F}$，Breaker 企图破坏所有超边。定义动态势能函数：
          $$\\Phi(\\mathcal{F}; M, B) = \\sum_{S \\in \\mathcal{F},\\, S \\cap B = \\emptyset} 2^{-|S \\setminus M|}$$
          若先手为 Maker 且初始 $\\Phi &lt; \\tfrac{1}{2}$（或先手为 Breaker 且 $\\Phi &lt; 1$），则每回合 Breaker 只需贪心抢占使<strong>贡献权重 $\\sum_{S \\ni v} 2^{-|S \\setminus M|}$ 最大</strong>的空闲点 $v$，即可在数学上锁死 $\\Phi$ 永不升至 $1$（任何超边都不会被占满），<code>choose_breaker_move</code> 以多项式时间输出必定逼和的必不败走法。若多条超边能分配到互不重叠的私人点对（<code>find_disjoint_pairing</code>），Breaker 只需对称跟从配对点更是无条件稳胜。
        </p>
      </div>

      <h2>20.3 动态区间 Nim 线段树（ACL 风格）与两类 Pass Nim 精确分类</h2>
      <ul>
        <li><strong>区间 XOR 修改 + $O(\\log N)$ 必胜步定位（<code>SegTreeNim</code>）</strong>：普通线段树只能区间异或求和；我们在每个节点额外维护两个 $64$-bit 状态掩码 <code>some_1</code>（区间内该 bit 至少存在一次 $1$）和 <code>some_0</code>（至少存在一次 $0$）。打下懒标记 $v$ 时只需两行位运算切换：$s'_1 = (s_1 \\mathbin{\\&} \\sim v) \\mid (s_0 \\mathbin{\\&} v)$、$s'_0 = (s_0 \\mathbin{\\&} \\sim v) \\mid (s_1 \\mathbin{\\&} v)$。当查询区间 $[l, r)$ 异或和 $X \\neq 0$ 时，沿着 <code>some_1</code> 包含 $\\operatorname{msb}(X)$ 的节点直接树上二分下潜，严格 $O(\\log N)$ 找出可合法减少石子的真实下标。</li>
        <li><strong>允许空过（Pass Nim）完全剖析</strong>：
          <ul>
            <li><strong>各自拥有独立 Pass（<code>individual_pass_wins(heaps, p1, p2)</code>）</strong>：若仅剩 $1$ 个非空堆，直接拿光使空局（空局禁 Pass）必胜；当 $\\ge 2$ 非空堆且非空时，若 $p_1 \\neq p_2$ 则 <strong>Pass 更多的一方无条件必胜</strong>（多一跳主动权）；当 $p_1 = p_2$ 时精确退化为普通 $\\bigoplus a_i \\neq 0$！</li>
            <li><strong>全局共享唯一次 Pass（<code>shared_pass_wins</code>）</strong>：Pass 未用且棋盘非空时，一旦 $\\bigoplus a_i = 0$ 立即交出 Pass 迫使对手无 Pass 面对零异或必胜；故此时除全零外的“假 $0$-异或态”反而成了必胜禁区，两堆的 $\\mathcal{P}$ 点精准表现为连续奇偶对 $(1,2),(3,4),(5,6),\\dots$，三堆以上可记忆化求解。</li>
          </ul>
        </li>
      </ul>

      <h2>20.4 通用 Negamax Alpha–Beta + Zobrist 置换表 + 迭代加深框架</h2>
      <p>
        对于分支大、状态多而难以获得显式代数公式的交互题 / 小棋盘博弈（如井字棋变形、有限步对抗搜索），<code>AlphaBetaSearcher&lt;Game&gt;</code> 通过 C++20 编译期泛型概念接入任意棋类，内置 $2^k$ 槽位 Zobrist TT（区分 <code>EXACT / LOWER / UPPER</code> 三界）、Hash Move 优先排序及毫秒级时间截止的迭代加深（Iterative Deepening），可在几万节点内秒算 $3\\times 3$ 井字棋全盘精确和棋值 $0$ 与强制堵杀着法。
      </p>

      ${renderCodeBlock("cpp/cp_ultimate_ext.hpp（核心框架：DPofGamesCounter · MakerBreakerSolver · SegTreeNim · AlphaBetaSearcher）", `#pragma once
#include "partizan_solver.hpp"
#include "take_break_sg.hpp"

namespace cp {
// 1. DPofGamesCounter::count_linear / count_matrix + dp_of_games_ab_dot(N, mod)
// 2. MakerBreakerSolver: erdos_selfridge_potential, choose_breaker_move, find_disjoint_pairing, maker_wins_exact
// 3. SegTreeNim: O(log N) range_xor / range_xor_sum / find_winning_move via (some_1, some_0) masks
// 4. PassNimSolver::individual_pass_wins & shared_pass_wins
// 5. AlphaBetaSearcher<Game>: Negamax + Zobrist TT (EXACT/LOWER/UPPER) + PV Ordering + ID
}`)}
      <p>
        <button type="button" class="code-modal-trigger" data-cpp="cpp/cp_ultimate_ext.hpp">查看完整 C++20 实现（cp_ultimate_ext.hpp · 706 行）</button>
      </p>
    `
  },

  {
    id: "problem-index",
    num: "26",
    title: "高阶博弈真题矩阵索引（90 题全景速查）",
    badge: "CF · AtCoder · 洛谷 · 牛客 · HDU · LC",
    summary: "按平台（Codeforces / AtCoder / 洛谷 / 牛客 / HDU / LeetCode / 经典理论）、核心思想专题与关键词实时过滤 90 道高含金量真题，每题附有站点结论直达、对应 C++20 模板弹窗与原题线索。",
    keywords: ["题库", "真题", "Codeforces", "AtCoder", "洛谷", "牛客", "HDU", "LeetCode", "索引", "过滤"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">真题总索引</span>
        <span class="badge">90 题全景映射 · 实时筛选 · 直达源码</span>
      </div>
      <h1 id="main-heading" tabindex="-1">高阶博弈真题矩阵索引（CF · AtCoder · 洛谷 · 牛客 · HDU · LC）</h1>
      <p>
        这里集中梳理了全站涉及的 90 道核心竞赛真题与经典实验题目。支持按<strong>平台胶囊筛选</strong>、<strong>专题章节下拉联动</strong>以及<strong>题号/算法关键词实时搜索</strong>；点击每一行的章节标签可回到对应理论推导，点击源码按钮即可直接弹出对应 C++20 模板文件。
      </p>
      ${renderProblemMatrixHtml()}
    `
  }
];
