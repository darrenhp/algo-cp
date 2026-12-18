import { renderCodeBlock } from "./utils.js";
import { DIAGRAMS } from "./diagrams.js";

export const ADVANCED_CHAPTERS = [
  {
    id: "surreal-partizan",
    num: "06",
    title: "不平等博弈与超现实数（Partizan & Surreal）",
    badge: "高阶巅峰 · Conway 理论",
    summary: "深度整合杜瑜皓集训队讲义、ONAG、hitonanode::DyadicRational 与 maspypy::Number_And_Star：从 Simplicity Rule 到 Switches 温度与 ω 序数。",
    keywords: ["超现实数", "Surreal", "不平等博弈", "Partizan", "DyadicRational", "NumberAndStar", "Switch", "温度", "Gift Horses", "杜瑜皓", "ABC229H"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">高阶 · 集训队 / AGC 压轴</span>
        <span class="badge">参考：杜瑜皓讲义 · hitonanode · maspypy · ONAG</span>
      </div>
      <h1 id="main-heading" tabindex="-1">不平等博弈（Partizan）与超现实数</h1>
      <p>
        当两位玩家（Left 与 Right）在同一个局面下拥有的合法操作集合不同时（例如 Blue-Red Hackenbush 中 Left 只能删蓝边、Right 只能删红边；或棋盘中 A 只能竖切、B 只能横切），SG 函数彻底失效。我们需要 Conway 创立的<strong>组合博弈论（CGT）</strong>与<strong>超现实数（Surreal Numbers）</strong>。
      </p>

      <h2>6.1 结局类（Outcome Classes）与递归构造 $\\{G^L \\mid G^R\\}$</h2>
      <p>
        任一局部局面记为 $G = \\{G^L \\mid G^R\\}$，其中 $G^L$ 为 Left 走一步后的局面集，$G^R$ 为 Right 走一步后的局面集。所有有限不平等博弈按谁先手必胜可分为四类：
      </p>
      <table>
        <caption>表 6.1：不平等博弈的四种结局类（Normal Play）</caption>
        <thead>
          <tr>
            <th scope="col">结局类</th>
            <th scope="col">胜负含义</th>
            <th scope="col">与 $0$ 的偏序关系</th>
            <th scope="col">典型代表</th>
          </tr>
        </thead>
        <tbody>
          <tr>
            <td>$\\mathscr{L}$（Positive）</td>
            <td>无论谁先手，<strong>Left 必胜</strong></td>
            <td>$G &gt; 0$</td>
            <td>$\\{0 \\mid \\} = 1,\\ \\{0 \\mid 1\\} = \\frac{1}{2}$</td>
          </tr>
          <tr>
            <td>$\\mathscr{R}$（Negative）</td>
            <td>无论谁先手，<strong>Right 必胜</strong></td>
            <td>$G &lt; 0$</td>
            <td>$\\{\\mid 0\\} = -1$</td>
          </tr>
          <tr>
            <td>$\\mathscr{P}$（Zero）</td>
            <td><strong>后手必胜</strong>（谁先动谁输）</td>
            <td>$G = 0$</td>
            <td>$\\{\\mid\\} = 0,\\ \\{-1 \\mid 1\\} = 0$</td>
          </tr>
          <tr>
            <td>$\\mathscr{N}$（Fuzzy）</td>
            <td><strong>先手必胜</strong>（与 $0$ 不可比）</td>
            <td>$G \\parallel 0$</td>
            <td>$* = \\{0 \\mid 0\\},\\ \\{1 \\mid -1\\} = \\pm 1$</td>
          </tr>
        </tbody>
      </table>
      <p>
        游戏的加法保持同构：$G + H = \\{G^L + H,\\ G + H^L \\mid G^R + H,\\ G + H^R\\}$；负游戏 $-G = \\{-G^R \\mid -G^L\\}$；且 $G \\ge H \\iff G - H \\ge 0$（Right 先手在 $G-H$ 中必败）。
      </p>

      <h2>6.2 Simplicity Rule 与 <code>DyadicRational</code></h2>
      <div class="callout theorem">
        <div class="callout-title">Simplicity Rule（最简超现实数定理）</div>
        <p>
          若 $G^L$ 与 $G^R$ 均为超现实数且满足 $\\max G^L &lt; \\min G^R$（即不存在模糊反转），则 $G = \\{L \\mid R\\}$ 等于严格夹在区间 $(L, R)$ 之间<strong>生日最早（分母为最小的 $2$ 的幂，若有整数则为绝对值最小的整数）</strong>的二进有理数！
        </p>
      </div>
      ${DIAGRAMS.surrealTree()}
      <p>
        例如：$\\{0 \\mid 1\\} = \\frac{1}{2}$，$\\{\\frac{1}{4} \\mid \\frac{3}{4}\\} = \\frac{1}{2}$，$\\{1 \\mid 3\\} = 2$，$\\{-3 \\mid 2\\} = 0$。
        <strong>hitonanode</strong>（<code>number/dyadic_rational.hpp</code>）和 <strong>maspypy</strong>（<code>game/dyadic_rational.hpp</code>）均使用整数部分 <code>integ</code> 与定点小数分子 <code>frac / 2^M</code> 精确表示二进有理数，并在 $O(1)$ 或位运算级别直接求出 $\\text{simplest}(l, r)$！
        典型应用题：<strong>AtCoder ABC229 H - Advance or Eat</strong>（棋盘每列独立，且不存在先手必胜态 $\\mathscr{N}$，故每列的值严格为二进有理数，直接相加判正负）。
      </p>

      <h2>6.3 <code>NumberAndStar</code> 与 Switches 温度理论</h2>
      <p>
        当 $L = R$ 时（例如带有绿边的混合 Hackenbush 或 <code>Cherries</code> / <code>Push</code> 棋盘），情况扩展为 $a + *b$（其中 $a$ 为二进有理数，$*b$ 为 Nimber）：
        <code>maspypy::Number_And_Star</code> 统一处理了 $x_L &lt; x_R$（退化为最简数，注意若 $L_m=0$ 需允许取边界 $x_L$ 邻域！）与 $x_L = x_R,\\ L_m = R_m$（得 $x_L + *L_m$）两类核心情形。
      </p>
      <p>
        若出现 $x_L &gt; x_R$（双方抢着先走都能获得巨大收益），则产生<strong>开关游戏（Switch）</strong> $G = \\{x \\mid y\\}\\ (x \\ge y)$，记为：
        $$\\{x \\mid y\\} = u + \\{v \\mid -v\\} = u \\pm v, \\qquad u = \\frac{x+y}{2},\\quad t(G) = v = \\frac{x-y}{2}$$
        其中 $t(G)$ 称为<strong>温度（Temperature）</strong>。多个开关并存时，双方最优策略是<strong>按温度从高到低交替抢占最热的 Switch</strong>（Thermography 理论）！
      </p>
      ${DIAGRAMS.thermographDiagram()}
      <div class="callout insight">
        <div class="callout-title">避数定理（Number Avoidance Theorem）与正则化简</div>
        <p>
          1. <strong>避数定理</strong>：当局面 $G + x$ 中既包含非数字的热博弈分量 $G$ 又包含纯数字分量 $x$ 时，如果存在能动 $G$ 的合法必胜走法，最优玩家<strong>绝不会先动纯数字 $x$</strong>。<br>
          2. <strong>正则形式（Canonical Form）</strong>：任何有限不平等博弈均可通过「删去被更优选项支配的劣选项」与「绕过可被对手立即反制的可逆步（Reversible Moves）」唯一化简为最简代表元。
        </p>
      </div>
      <p>杜瑜皓论文中给出的经典模型包括：</p>
      <ul>
        <li><strong>Dominoes（棋盘多米诺）</strong>：Left 只能竖放，Right 只能横放。$2 \\times 2$ 盘面为 $\\{1 \\mid -1\\} = \\pm 1$，$2 \\times 3$ 盘面为 $\\{2 \\mid -\\frac{1}{2}\\}$。</li>
        <li><strong>无穷小量（Infinitesimals）$\\uparrow = \\{0 \\mid *\\}$</strong>：满足 $\\forall n \\ge 1,\\ 0 &lt; \\uparrow &lt; \\frac{1}{2^n}$，但 $\\uparrow + \\uparrow + *$ 中 Left 依然优势；判断跳蛤（Toads-and-Frogs）子集和胜负时常需比较整数项、$\\uparrow$ 个数与 $*$ 奇偶性。</li>
        <li><strong>Gift Horses Principle（赠马原则）</strong>：若 $H &lt; G$ 或 $H \\parallel G$，把 $H$ 加入 $G^L$ 不会改变 $G$ 的博弈等价类（用于化简复杂递归式，如 $2\\uparrow + * = \\{0 \\mid \\uparrow\\} = \\{\\uparrow \\mid \\uparrow\\}$）。</li>
        <li><strong>无限序数 $\\omega$ 与 $1/\\omega$</strong>：对于允许无限展开括号的 01 串 Hackenbush（例如无限条连续蓝边代表 $\\omega$，括号内的周期串求和为有限二进/分数项，括号后缀相当于 $O(1/\\omega)$ 无穷小量），通过按 $(\\omega\\text{ 系数},\\ 1\\text{ 系数},\\ 1/\\omega\\text{ 系数})$ 字典序比较即可判定全局胜负！</li>
      </ul>

      ${renderCodeBlock("cpp/partizan_solver.hpp (NumberAndStar + DyadicRational, ACL / hitonanode style)", `
#pragma once
#include "dyadic_rational.hpp"
#include <algorithm>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace cpgame {

struct NumberAndStar {
    using D = DyadicRational<long long>;
    D a;
    int b;

    constexpr NumberAndStar(D a_ = 0, int b_ = 0) noexcept : a(a_), b(b_) {}

    NumberAndStar &operator+=(const NumberAndStar &rhs) noexcept {
        a += rhs.a; b ^= rhs.b; return *this;
    }
    NumberAndStar operator+(const NumberAndStar &rhs) const noexcept { return NumberAndStar(*this) += rhs; }
    NumberAndStar operator-() const noexcept { return NumberAndStar(-a, b); }

    // {left_wins_if_left_starts, right_wins_if_right_starts}
    std::pair<bool, bool> outcome() const noexcept {
        if (a > D(0)) return {true, false};
        if (a < D(0)) return {false, true};
        if (b == 0) return {false, false};
        return {true, true};
    }

    static std::pair<bool, NumberAndStar> from_options(
        const std::vector<NumberAndStar> &left_ops,
        const std::vector<NumberAndStar> &right_ops) {
        D xl = D::neg_inf(), xr = D::inf();
        std::vector<int> lb, rb;
        for (const auto &t : left_ops) {
            if (t.a > xl) { xl = t.a; lb.clear(); }
            if (t.a == xl) lb.push_back(t.b);
        }
        for (const auto &t : right_ops) {
            if (t.a < xr) { xr = t.a; rb.clear(); }
            if (t.a == xr) rb.push_back(t.b);
        }
        auto mex = [](std::vector<int> &v) {
            std::sort(v.begin(), v.end());
            v.erase(std::unique(v.begin(), v.end()), v.end());
            int m = 0;
            for (int x : v) { if (x == m) ++m; else if (x > m) break; }
            return m;
        };
        int lm = mex(lb), rm = mex(rb);
        if (xl < xr) return {true, NumberAndStar(D::simplest(xl, xr, lm == 0, rm == 0), 0)};
        if (xl == xr && lm == rm) return {true, NumberAndStar(xl, lm)};
        return {false, NumberAndStar(0, 0)};
    }
};

} // namespace cpgame
      `)}
    `
  },

  {
    id: "cat-and-mouse",
    num: "07",
    title: "专题：猫鼠追逐与有环图逆推（Cat & Mouse）",
    badge: "专题深度解析 · maspypy",
    summary: "针对带环图的双人追逐与图博弈：乘积状态图构建、三色逆推分析（Retrograde BFS）、平局环自然收敛、胜者最短与败者最长回合数（end_turn）、带权 Min-Max Dijkstra 及图论退缩（Cops & Robbers）。",
    keywords: ["猫鼠追逐", "Cat and Mouse", "maspypy", "Graph_Game", "逆推", "Retrograde Analysis", "平局", "环", "ABC261", "ABC209", "Cops and Robbers", "end_turn"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">专题 · 图上追逐与有环博弈</span>
        <span class="badge">参考：maspypy::graph_game.hpp · LeetCode 913 · ABC261 Ex · ABC209 E</span>
      </div>
      <h1 id="main-heading" tabindex="-1">专题：猫鼠追逐与有环图逆推分析</h1>
      <p>
        经典 SG 定理要求状态转移图必须是 <strong>DAG（无环）</strong>。一旦博弈允许棋子兜圈子、或者追逐者（Cat）与逃逸者（Mouse）在一般无向/有向图上博弈，状态图必然包含大量有向环——此时传统的递归记忆化搜索不仅可能死循环，还会因“在环上兜圈到底算谁赢还是平局”而产生逻辑错误。
      </p>

      <h2>7.1 状态乘积图（Product State Graph）建模</h2>
      <p>
        以经典的猫鼠追逐（如 LeetCode 913 / 网格或一般图追捕）为例，任何单点信息都不足以描述局面，必须将博弈映射到<strong>乘积状态图</strong>上：
      </p>
      $$\\text{State} = (m,\\ c,\\ t), \\qquad m \\in V_{\\text{mouse}},\\quad c \\in V_{\\text{cat}},\\quad t \\in \\{0\\text{ (Mouse)},\\ 1\\text{ (Cat)}\\}$$
      <p>
        状态总数 $S = 2N^2$，转移边数 $E_{\\text{state}} = O(NM)$：
      </p>
      <ul>
        <li>若 $t = 0$（Mouse 回合），$(m, c, 0) \\to (m', c, 1)$（枚举 $m$ 的邻边；若有停留规则可加自环 $(m,c,0) \\to (m,c,1)$）；</li>
        <li>若 $t = 1$（Cat 回合），$(m, c, 1) \\to (m, c', 0)$（若规则禁止猫进鼠洞 $0$，则过滤掉 $c'=0$）。</li>
      </ul>
      <p>
        <strong>显式终局（Terminal States）</strong>：
      </p>
      <ul>
        <li>$m = \\text{hole}$：老鼠逃脱成功（对于 $(hole, c, 0)$ 为 <code>Win</code>，对于 $(hole, c, 1)$ 为 <code>Lose</code>）；</li>
        <li>$c = m\\ (m \\neq \\text{hole})$：猫抓到老鼠（对于 $(m, m, 1)$ 为 <code>Win</code>，对于 $(m, m, 0)$ 为 <code>Lose</code>）。</li>
      </ul>

      <h2>7.2 三色逆推（Retrograde Analysis）与环的收敛机制</h2>
      <p>
        观察 <code>maspypy/library/game/graph_game.hpp</code> 的通用架构：只要把任意双人交替游戏写成“当前回合玩家无法移动或落入显式败局则输”的一般有向图 $G$，就可以通过<strong>反向拓扑式 BFS</strong> 严格分离 <code>Win</code>、<code>Lose</code> 与 <code>Draw</code>：
      </p>
      <div class="callout theorem">
        <div class="callout-title">Retrograde BFS 三条铁律</div>
        <ol>
          <li><strong>出度初始化</strong>：为每个非终局状态 $u$ 记录未确定后继数 <code>outdeg[u]</code> $= |\\text{adj}[u]|$；初始全标为 <code>Draw</code>。</li>
          <li><strong>必胜短路传播（Existential Rule）</strong>：只要从队头弹出一个 <code>Lose</code> 状态 $v$，其所有尚未定性的前驱 $p$（通过反向边 $v \\to_{\\text{rev}} p$）只需一步走到 $v$ 即可让对手必败，因此 $p$ <strong>立刻锁定为 <code>Win</code> 并入队</strong>！</li>
          <li><strong>必败全灭传播（Universal Rule）</strong>：当弹出一个 <code>Win</code> 状态 $v$ 时，它对其前驱 $p$ 而言是一条“送人头”的边，将 <code>outdeg[p]--</code>；只有当 <code>outdeg[p] == 0</code>（即 $p$ 的<strong>全部出边</strong>都通向对手必胜态）时，$p$ 才被迫锁定为 <code>Lose</code> 并入队！</li>
        </ol>
      </div>
      <p>
        <strong>为什么环会自动收敛为 Draw？</strong><br>
        如果双方都能在某个环上维持平衡（自己都有一条不走向对手必胜态的出边），那么该环上节点的 <code>outdeg</code> 永远无法清零，也等不到一个 <code>Lose</code> 后继让它短路。BFS 队列清空后，所有残余节点天然就是数学严格意义下的 <strong>Draw（平局）</strong>！
      </p>
      ${DIAGRAMS.catMouseRetrograde()}

      <h2>7.3 <code>maspypy::Graph_Game</code> 的精髓：<code>end_turn</code> 与 <code>best_strategy</code></h2>
      <p>
        在 <code>maspypy/library/game/graph_game.hpp</code> 中，不仅计算 <code>win / lose</code>，还计算了极其有用的两个数组：
      </p>
      <ul>
        <li><code>end_turn[v]</code>：假设<strong>胜者希望尽快结束游戏（最小化回合数），败者希望尽量拖延游戏（最大化回合数）</strong>，从状态 $v$ 出发的博弈总步数；</li>
        <li><code>best_strategy[v]</code>：在最优对弈下当前玩家应走到的下一个节点。</li>
      </ul>
      <div class="callout insight">
        <div class="callout-title">为什么普通队列 BFS 就能算对 unweighted 的 <code>end_turn</code>？</div>
        <p>
          设 $v$ 为 <code>Win</code> 点，它被<strong>第一个</strong>出队的 <code>Lose</code> 后继 $u$ 触发，且在单步权值均为 $1$ 的图上，所有终局在第 $0$ 层入队：每个 <code>Lose</code> 节点 $u$ 只有等到它<strong>最大</strong> <code>end_turn</code> 的 <code>Win</code> 后继出队后，<code>outdeg[u]</code> 才会清零入队。因此所有被定性的状态在队列中按 <code>end_turn</code> <strong>天然单调不降</strong>出队！
          于是第一个触发 <code>Win</code> 的后继一定是 <code>end_turn</code> 最小的，而 <code>Lose</code> 点在入队时遍历一次所有出边取 <code>max(end_turn[to] + 1)</code> 即可得到最大拖延步数！
        </p>
      </div>
      <p>
        <strong>常见陷阱（为什么要写两套代码）</strong>：<br>
        如果边权<strong>不再是 $1$</strong>（例如 <strong>AtCoder ABC261 Ex - Game on Graph</strong>：每条有向边带非负权 $w$，先手最小化总权、后手最大化总权且若能无限循环则输出 <code>INFINITY</code>），单调队列性质失效！此时必须把 <code>queue</code> 换成<strong>优先队列（Min-Max Dijkstra）</strong>：对 <code>Min</code> 节点一旦找到更小候选值就松弛入堆，对 <code>Max</code> 节点则只在 <code>--rem_out == 0</code> 时以所有出边最大值入堆（详见下面第二份代码 <code>WeightedGraphGame</code>）。
      </p>
      ${DIAGRAMS.weightedAndChordal()}

      <h2>7.4 经典猫鼠 / 追逐与图博弈题单</h2>
      <table>
        <caption>表 7.1：猫鼠追逐与有环图博弈高阶代表题</caption>
        <thead>
          <tr>
            <th scope="col">题目 / 来源</th>
            <th scope="col">状态与特殊规则</th>
            <th scope="col">核心技巧</th>
          </tr>
        </thead>
        <tbody>
          <tr>
            <td><strong>LeetCode 913 / 1728</strong> (Cat and Mouse I &amp; II)</td>
            <td>图 / 网格跳跃，食物点与最大步数/无限环</td>
            <td>$2N^2$ 或 $2(HW)^2$ 乘积图 + 三色逆推</td>
          </tr>
          <tr>
            <td><strong>AtCoder ABC209 E</strong> (Shiritori)</td>
            <td>单词接龙有向图（可能含自环与环）</td>
            <td>状态压成前后 $3$ 字符点，直接套用 <code>GraphGame</code></td>
          </tr>
          <tr>
            <td><strong>AtCoder ABC261 Ex</strong> (Game on Graph)</td>
            <td>带边权有向图，Min vs Max（平局记为 $\\infty$）</td>
            <td><code>WeightedGraphGame</code>（Min-Max Dijkstra 逆推）</td>
          </tr>
          <tr>
            <td><strong>CF 917B / CF 786A</strong> (Berzerk)</td>
            <td>环形位移，允许周期步数列表</td>
            <td>$2N$ 状态逆推，利用 <code>win/lose/loop</code> 三色 BFS</td>
          </tr>
          <tr>
            <td><strong>Cops and Robbers（图论警察抓小偷）</strong></td>
            <td>$k$ 只猫与 $1$ 只鼠，判定 Cop Number $c(G)$</td>
            <td>状态 $O(N^{k+1})$ 逆推；弦图（Chordal Graph）因存在单调退缩（Retract / Pitfall）必有 $c(G)=1$</td>
          </tr>
        </tbody>
      </table>

      <h2>7.5 从算法逆推到纯图论：Cops &amp; Robbers 的弦图结构</h2>
      <p>
        当 $N$ 大到无法建立 $N^2$ 乘积图时（例如 $N = 10^5$ 的树或弦图上的猫鼠追逐），必须挖掘图的结构性质：
      </p>
      <ul>
        <li><strong>树上的猫鼠追逐</strong>：若双方交替移动且猫不能穿过鼠洞，先对比 <code>dist(mouse, v)</code> 与 <code>dist(cat, v)</code>；若追求最优步数，常用换根 / 直径 / 最近公共祖先（LCA）确定鼠能抵达的最深逃亡节点（如 CF815C / CF954 / 经典树上捉迷藏）。</li>
        <li><strong>Win-Cop 图与 Retract（弦图 $c(G)=1$）</strong>：图 $G$ 上 $1$ 只警察必能抓住 $1$ 个小偷 $\\iff$ 图 $G$ 是可拆解图（Dismantlable Graph）：存在一个顶点消去序 $v_1,\\dots,v_n$，使得在子图 $G[\\{v_i,\\dots,v_n\\}]$ 中总是存在一个“角落点（Corner）”$v_i$，其闭邻域被另一个点 $u$ 的闭邻域包含（$N[v_i] \\subseteq N[u]$）。所有<strong>弦图（Chordal Graphs）</strong>均满足该性质，故必有 $c(G)=1$！</li>
      </ul>

      ${renderCodeBlock("cpp/cat_mouse_game.hpp & cpp/graph_game.hpp (ACL / maspypy style)", `
#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <queue>
#include <vector>

namespace cpgame {

struct GraphGame {
    enum class Outcome : int { Draw = 0, Win = 1, Lose = -1 };

    int n;
    std::vector<std::vector<int>> adj, radj;
    std::vector<Outcome> outcome;
    std::vector<int> end_turn, best_strategy;

    explicit GraphGame(int n_ = 0) : n(n_), adj(n_), radj(n_) {}
    void add_edge(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        adj[u].push_back(v);
        radj[v].push_back(u);
    }

    void solve(const std::vector<Outcome> &forced = {}) {
        std::vector<int> outdeg(n);
        outcome.assign(n, Outcome::Draw);
        end_turn.assign(n, std::numeric_limits<int>::max() / 2);
        best_strategy.assign(n, -1);

        std::queue<int> que;
        for (int v = 0; v < n; ++v) {
            outdeg[v] = static_cast<int>(adj[v].size());
            if (!forced.empty() && forced[v] != Outcome::Draw) {
                outcome[v] = forced[v];
                end_turn[v] = 0;
                que.push(v);
            } else if (outdeg[v] == 0) {
                outcome[v] = Outcome::Lose;
                end_turn[v] = 0;
                que.push(v);
            }
        }
        while (!que.empty()) {
            int v = que.front();
            que.pop();
            for (int p : radj[v]) {
                if (outcome[p] != Outcome::Draw) continue;
                if (outcome[v] == Outcome::Lose) {
                    outcome[p] = Outcome::Win;
                    end_turn[p] = end_turn[v] + 1;
                    best_strategy[p] = v;
                    que.push(p);
                } else if (--outdeg[p] == 0) {
                    outcome[p] = Outcome::Lose;
                    int mx = -1;
                    for (int to : adj[p]) {
                        if (end_turn[to] + 1 > mx) {
                            mx = end_turn[to] + 1;
                            best_strategy[p] = to;
                        }
                    }
                    end_turn[p] = mx;
                    que.push(p);
                }
            }
        }
    }
};

struct CatAndMouseGame {
    int n, hole;
    bool cat_can_enter_hole;
    GraphGame game;

    CatAndMouseGame(int n_, const std::vector<std::vector<int>> &g, int hole_ = 0, bool enter_hole = false)
        : n(n_), hole(hole_), cat_can_enter_hole(enter_hole), game(2 * n_ * n_) {
        std::vector<GraphGame::Outcome> forced(2 * n * n, GraphGame::Outcome::Draw);
        for (int m = 0; m < n; ++m) {
            for (int c = 0; c < n; ++c) {
                for (int t = 0; t < 2; ++t) {
                    int s = state_id(m, c, t);
                    if (m == hole) {
                        forced[s] = (t == 0 ? GraphGame::Outcome::Win : GraphGame::Outcome::Lose);
                    } else if (m == c) {
                        forced[s] = (t == 1 ? GraphGame::Outcome::Win : GraphGame::Outcome::Lose);
                    } else if (t == 0) {
                        for (int nm : g[m]) game.add_edge(s, state_id(nm, c, 1));
                    } else {
                        for (int nc : g[c]) {
                            if (!cat_can_enter_hole && nc == hole) continue;
                            game.add_edge(s, state_id(m, nc, 0));
                        }
                    }
                }
            }
        }
        game.solve(forced);
    }

    int state_id(int mouse, int cat, int turn) const noexcept { return ((mouse * n + cat) << 1) | turn; }
};

} // namespace cpgame
      `)}

      ${renderCodeBlock("cpp/weighted_graph_game.hpp (Min-Max Dijkstra for ABC261 Ex)", `
#pragma once
#include <cassert>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace cpgame {

struct WeightedGraphGame {
    static constexpr long long INF = std::numeric_limits<long long>::max() / 4;
    struct Edge { int to; long long w; };
    int n;
    std::vector<std::vector<Edge>> adj, radj;

    explicit WeightedGraphGame(int n_ = 0) : n(n_), adj(n_), radj(n_) {}
    void add_edge(int u, int v, long long w) {
        adj[u].push_back({v, w});
        radj[v].push_back({u, w});
    }

    std::vector<long long> solve() const {
        const int S = 2 * n;
        std::vector<long long> dp(S, INF);
        std::vector<int> rem_out(S, 0);
        std::vector<bool> fixed(S, false);
        using P = std::pair<long long, int>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

        for (int v = 0; v < n; ++v) {
            for (int t = 0; t < 2; ++t) {
                int s = (v << 1) | t;
                rem_out[s] = static_cast<int>(adj[v].size());
                if (rem_out[s] == 0) { dp[s] = 0; pq.push({0, s}); }
                else if (t == 1) { dp[s] = 0; }
            }
        }
        while (!pq.empty()) {
            auto [d, s] = pq.top(); pq.pop();
            if (fixed[s]) continue;
            fixed[s] = true;
            dp[s] = d;
            int v = s >> 1, pt = (s & 1) ^ 1;
            for (const auto &e : radj[v]) {
                int ps = (e.to << 1) | pt;
                if (fixed[ps]) continue;
                long long cand = d + e.w;
                if (pt == 0) {
                    if (cand < dp[ps]) { dp[ps] = cand; pq.push({cand, ps}); }
                } else {
                    if (cand > dp[ps]) dp[ps] = cand;
                    if (--rem_out[ps] == 0) pq.push({dp[ps], ps});
                }
            }
        }
        return dp;
    }
};

} // namespace cpgame
      `)}
    `
  },

  {
    id: "zero-sum-lp",
    num: "08",
    title: "零和矩阵博弈、混合策略与线性规划",
    badge: "非组合博弈 · Minimax",
    summary: "当双方同时行动（非完全序贯信息）时：Von Neumann Minimax 定理、严格支配消去、单纯形法 / 对偶 LP 求解最优混合策略。",
    keywords: ["零和博弈", "Minimax", "混合策略", "Nash均衡", "线性规划", "Simplex", "Ferguson", "同时博弈"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">矩阵博弈 × 优化</span>
        <span class="badge">参考：OI Wiki 零和 · Ferguson Part II</span>
      </div>
      <h1 id="main-heading" tabindex="-1">零和矩阵博弈、混合策略与线性规划</h1>
      <p>
        区别于轮流公开决策的组合博弈，若两位玩家<strong>同时决策</strong>（如剪刀石头布、离散扑克下注、攻防分配），纯策略下往往不存在鞍点（Saddle Point），必须引入随机化的<strong>混合策略（Mixed Strategy）</strong>。
      </p>

      <h2>8.1 Von Neumann Minimax 定理与支配原则</h2>
      <p>
        设行玩家（I）有 $m$ 个策略、列玩家（II）有 $n$ 个策略，收益矩阵为 $A \\in \\mathbb{R}^{m\\times n}$（I 希望最大化期望收益 $\\mathbf{p}^\\top A \\mathbf{q}$，II 希望最小化它）。
      </p>
      <div class="callout theorem">
        <div class="callout-title">Minimax 定理（von Neumann, 1928）</div>
        <p>
          在紧凸策略单纯形 $\\Delta_m, \\Delta_n$ 上，极大极小值与极小极大值严格相等（即必存在混合策略纳什均衡）：
          $$V = \\max_{\\mathbf{p} \\in \\Delta_m} \\min_{\\mathbf{q} \\in \\Delta_n} \\mathbf{p}^\\top A \\mathbf{q} = \\min_{\\mathbf{q} \\in \\Delta_n} \\max_{\\mathbf{p} \\in \\Delta_m} \\mathbf{p}^\\top A \\mathbf{q}$$
        </p>
      </div>
      <p>
        <strong>快速降维技巧（竞赛常见）</strong>：
      </p>
      ${DIAGRAMS.zeroSumEnvelope()}
      <ul>
        <li><strong>严格/弱支配策略消去</strong>：若行 $i$ 处处不优于另一行（或凸组合）$i'$，则可直接删除行 $i$；迭代消去后常可退化为 $2 \\times 2$ 或对角矩阵。</li>
        <li><strong>$2 \\times 2$ 解析公式</strong>：若无鞍点，最优混合策略必定使对手两个纯策略收益无差异（Indifference Principle）：
          $$p_1 = \\frac{a_{22}-a_{21}}{a_{11}+a_{22}-a_{12}-a_{21}}, \\qquad V = \\frac{a_{11}a_{22}-a_{12}a_{21}}{a_{11}+a_{22}-a_{12}-a_{21}}$$
        </li>
      </ul>

      <h2>8.2 归约为标准线性规划（Simplex）</h2>
      <p>
        先给矩阵所有元素加上足够大的常数 $C$ 使 $A' = A + C &gt; 0$（从而保证博弈值 $V' &gt; 0$，最优策略不变）。令 $x_i = p_i / V'$，则行玩家的极大极小问题等价于标准线性规划：
        $$\\min \\sum_{i=1}^m x_i \\qquad \\text{s.t.} \\quad (A')^\\top \\mathbf{x} \\ge \\mathbf{1},\\quad \\mathbf{x} \\ge \\mathbf{0}$$
        其对偶规划恰好给出列玩家的最优混合策略 $\\mathbf{q} = V' \\mathbf{y}$！在算法竞赛中，当 $m,n \\le 100$ 时可用单纯形法直接求解；当一边维度极小（如 $m=2$）时可直接三分或求上凸包交点（如 <strong>Codeforces / ICPC 混合策略压轴题</strong>）。
      </p>

      ${renderCodeBlock("cpp/matrix_game_simplex.hpp (Zero-Sum LP Solver, ACL style)", `
#pragma once
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

namespace cpgame {

// Solves 2-player zero-sum matrix game value V using Simplex on the LP reduction:
// Shift A so min(A) > 0; minimize sum(x) s.t. A^T x >= 1, x >= 0; V = 1/sum(x) - shift.
inline double solve_zero_sum_matrix_game(const std::vector<std::vector<double>> &A) {
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(A[0].size());
    double min_val = A[0][0];
    for (const auto &row : A)
        for (double v : row) min_val = std::min(min_val, v);
    double shift = (min_val <= 1.0) ? (1.0 - min_val) : 0.0;

    // Dual formulation (maximize sum(y) s.t. A' y <= 1, y >= 0) -> standard Simplex!
    // Tableau size: (m + 1) x (n + 1)
    std::vector<std::vector<double>> tab(m + 1, std::vector<double>(n + 1, 0.0));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) tab[i][j] = A[i][j] + shift;
        tab[i][n] = 1.0;
    }
    for (int j = 0; j < n; ++j) tab[m][j] = -1.0;

    constexpr double EPS = 1e-10;
    while (true) {
        int col = -1;
        for (int j = 0; j < n; ++j) {
            if (tab[m][j] < -EPS && (col == -1 || tab[m][j] < tab[m][col])) col = j;
        }
        if (col == -1) break;
        int row = -1;
        double best_ratio = std::numeric_limits<double>::infinity();
        for (int i = 0; i < m; ++i) {
            if (tab[i][col] > EPS) {
                double r = tab[i][n] / tab[i][col];
                if (r < best_ratio) { best_ratio = r; row = i; }
            }
        }
        if (row == -1) break;
        double piv = tab[row][col];
        for (int j = 0; j <= n; ++j) tab[row][j] /= piv;
        for (int i = 0; i <= m; ++i) {
            if (i == row || std::abs(tab[i][col]) < EPS) continue;
            double f = tab[i][col];
            for (int j = 0; j <= n; ++j) tab[i][j] -= f * tab[row][j];
        }
    }
    double max_sum_y = tab[m][n];
    return 1.0 / max_sum_y - shift;
}

} // namespace cpgame
      `)}
    `
  },

  {
    id: "interactive-lab",
    num: "25",
    title: "交互式博弈论实验室",
    badge: "可视化沙盒",
    summary: "七个可直接在浏览器运行的高阶交互实验室：猫鼠追逐自动逆推、Nimber F_{2^64} 计算器、超现实数 & Hackenbush 交互树、SG 周期 & Moore Nim_k 验证器、双矩阵 Nash & Shapley Core 计算器、人机最优 AI 对弈（Lab 6），以及 Omnibus 前沿博弈沙盒（Lab 7：Penney / Ulam / k-Cops）。",
    keywords: ["交互", "模拟器", "猫鼠", "逆推可视化", "Nimber计算器", "Hackenbush", "超现实数计算器", "Moore Nim", "人机对弈", "Chomp", "Dots and Boxes"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">交互式实验室</span>
        <span class="badge">纯客户端实时计算 · 零延迟 · 7 个独立沙盒</span>
      </div>
      <h1 id="main-heading" tabindex="-1">交互式博弈论实验室</h1>
      <p>通过七个实时模拟器直观验证全书核心理论：动画观察有环猫鼠图逆推如何波前传播并收敛出平局环，直接演算 $64$-bit Nimber 域与 $x^2+x=a$，交互式拆解 Hackenbush 边观察超现实数变化，探测 Take-and-Break SG 周期与 Moore's $\\text{Nim}_k$，在线求解一般和双矩阵 Nash 均衡与三人联盟 Shapley Value / Core，在 <strong>Lab 6</strong> 中直接与最优 AI 展开 Chomp、Toads-and-Frogs、Dots-and-Boxes 及猫鼠追逐对弈，并在 <strong>Lab 7</strong> 中实操 Penney 非传递硬币、Ulam 谎言与多警察追逃。</p>

      <h2>Lab 1：猫鼠追逐逆推模拟器（Retrograde Analysis）</h2>
      <div class="lab-panel" id="cat-mouse-lab">
        <div class="lab-controls">
          <span class="control-pair">
            <label for="cm-preset">预设图：</label>
            <select id="cm-preset" class="lab-select">
              <option value="lc913">经典 LeetCode 913 图（含 Draw 环）</option>
              <option value="trap">双环陷阱图（Cat 防守成环）</option>
              <option value="grid6">多分支网格陷阱（6 点环网）</option>
              <option value="line">树形通道 0-1-2-3-4（无环必分胜负）</option>
            </select>
          </span>
          <span class="control-pair">
            <label for="cm-turn">查看回合：</label>
            <select id="cm-turn" class="lab-select">
              <option value="0">Mouse 回合 (t=0)</option>
              <option value="1">Cat 回合 (t=1)</option>
            </select>
          </span>
          <div class="btn-group">
            <button type="button" class="btn primary" id="cm-step">单步逆推</button>
            <button type="button" class="btn" id="cm-play">自动演示 ▶</button>
            <button type="button" class="btn" id="cm-run">运行至收敛</button>
            <button type="button" class="btn" id="cm-reset">重置</button>
          </div>
        </div>
        <div class="lab-split">
          <div>
            <svg id="cm-svg" class="svg-stage" viewBox="0 0 480 300" role="img" aria-label="猫鼠追逐图与节点选择画布"></svg>
            <p style="margin-block-start:0.5rem;font-size:0.84rem;color:var(--text-secondary)">
              交互提示：点击图中节点切换 <strong>Mouse (M)</strong> 与 <strong>Cat (C)</strong> 位置（Shift+点击或右侧按钮切换目标）；绿圈 <strong>0</strong> 为鼠洞，绿色虚线边为 <code>best_strategy</code>。
            </p>
          </div>
          <div class="state-inspector" id="cm-inspector" aria-live="polite"></div>
        </div>
      </div>

      <h2>Lab 2：Nimber $\\mathbb{F}_{2^{64}}$ 运算器与 Turning Corners 表</h2>
      <div class="lab-panel" id="nimber-lab">
        <div class="lab-controls">
          <span class="control-pair">
            <label for="nim-a">a =</label>
            <input type="text" id="nim-a" class="lab-input mono" value="256" size="14">
          </span>
          <span class="control-pair">
            <label for="nim-b">b =</label>
            <input type="text" id="nim-b" class="lab-input mono" value="256" size="14">
          </span>
          <button type="button" class="btn primary" id="nim-calc">计算 a⊕b · a⊗b · a⁻¹ · √a · x²+x=a</button>
        </div>
        <div id="nim-output" class="state-inspector" aria-live="polite"></div>
        <h3 style="margin-block-start:1rem">Turning Corners SG 值表 $g(x,y) = x \\otimes y$（$0 \\le x,y &lt; 16$）</h3>
        <div id="nim-table-wrap"></div>
      </div>

      <h2>Lab 3：超现实数 $\\{L \\mid R\\}$ 与 Blue-Red-Green Hackenbush</h2>
      <div class="lab-panel" id="hackenbush-lab">
        <div class="lab-controls">
          <span class="control-pair">
            <label for="sur-l">Left 集合 $L$：</label>
            <input type="text" id="sur-l" class="lab-input mono" value="0, 0.5" size="12">
          </span>
          <span class="control-pair">
            <label for="sur-r">Right 集合 $R$：</label>
            <input type="text" id="sur-r" class="lab-input mono" value="1" size="12">
          </span>
          <button type="button" class="btn primary" id="sur-eval">求 $\\{L \\mid R\\}$ 值与温度</button>
        </div>
        <div id="sur-output" class="state-inspector" aria-live="polite"></div>

        <h3 style="margin-block-start:1.25rem">可点击 Hackenbush 树（点击任意边删除它及不连通悬空子树）</h3>
        <div class="lab-controls">
          <button type="button" class="btn" id="hb-reset">恢复默认混合树</button>
          <span id="hb-status" class="badge level-adv"></span>
        </div>
        <svg id="hb-svg" class="svg-stage" viewBox="0 0 480 240" role="img" aria-label="交互式 Hackenbush 树画布"></svg>
      </div>

      <h2>Lab 4：SG 周期探测与 Moore's $\\text{Nim}_k$ 进制平衡验证器</h2>
      <div class="lab-panel" id="sg-moore-lab">
        <div class="lab-controls">
          <span class="control-pair">
            <label for="sg-sub-set">可取石子集合 S：</label>
            <input type="text" id="sg-sub-set" class="lab-input mono" value="1, 3, 4" size="14">
          </span>
          <button type="button" class="btn primary" id="sg-detect-btn">计算前 48 项并探测 SG 周期</button>
        </div>
        <div id="sg-period-out" class="state-inspector" aria-live="polite"></div>

        <div class="lab-controls" style="margin-block-start:1.1rem">
          <span class="control-pair">
            <label for="moore-piles">石子堆：</label>
            <input type="text" id="moore-piles" class="lab-input mono" value="5, 5, 5" size="14">
          </span>
          <span class="control-pair">
            <label for="moore-k">最多同时选 k =</label>
            <input type="number" id="moore-k" class="lab-input mono" value="2" min="1" max="10" style="inline-size:4.5rem">
          </span>
          <button type="button" class="btn primary" id="moore-check-btn">检验 Moore Nimₖ</button>
        </div>
        <div id="moore-out" class="state-inspector" aria-live="polite"></div>
      </div>

      <h2>Lab 5：一般和双矩阵 Nash 均衡与联盟 Shapley / Core 计算器</h2>
      <div class="lab-panel" id="nash-shapley-lab">
        <div class="lab-controls">
          <span class="control-pair">
            <label for="nash-preset">双矩阵预设：</label>
            <select id="nash-preset" class="lab-select">
              <option value="bos">性别之战 (2,1 / 0,0 / 0,0 / 1,2)</option>
              <option value="pd">囚徒困境 (3,3 / 0,5 / 5,0 / 1,1)</option>
              <option value="chicken">胆小鬼博弈 (0,0 / -1,1 / 1,-1 / -5,-5)</option>
            </select>
          </span>
          <span class="control-pair">
            <label>(R1,C1):</label>
            <input type="number" id="n-a00" class="lab-input mono" value="2" style="inline-size:3.2rem">
            <input type="number" id="n-b00" class="lab-input mono" value="1" style="inline-size:3.2rem">
          </span>
          <span class="control-pair">
            <label>(R1,C2):</label>
            <input type="number" id="n-a01" class="lab-input mono" value="0" style="inline-size:3.2rem">
            <input type="number" id="n-b01" class="lab-input mono" value="0" style="inline-size:3.2rem">
          </span>
          <span class="control-pair">
            <label>(R2,C1):</label>
            <input type="number" id="n-a10" class="lab-input mono" value="0" style="inline-size:3.2rem">
            <input type="number" id="n-b10" class="lab-input mono" value="0" style="inline-size:3.2rem">
          </span>
          <span class="control-pair">
            <label>(R2,C2):</label>
            <input type="number" id="n-a11" class="lab-input mono" value="1" style="inline-size:3.2rem">
            <input type="number" id="n-b11" class="lab-input mono" value="2" style="inline-size:3.2rem">
          </span>
          <button type="button" class="btn primary" id="nash-solve-btn">求安全水平与全部 Nash 均衡</button>
        </div>
        <div id="nash-out" class="state-inspector" aria-live="polite"></div>

        <div class="lab-controls" style="margin-block-start:1.1rem">
          <span class="control-pair">
            <label for="shapley-preset">三人联盟预设：</label>
            <select id="shapley-preset" class="lab-select">
              <option value="glove">手套博弈 (1左手 vs 2,3右手)</option>
              <option value="majority">多数表决简单博弈</option>
              <option value="airport">合作航道 / 核心非空算例</option>
            </select>
          </span>
          <span class="control-pair"><label>v(1)=</label><input type="number" id="sh-1" class="lab-input mono" value="0" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(2)=</label><input type="number" id="sh-2" class="lab-input mono" value="0" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(3)=</label><input type="number" id="sh-3" class="lab-input mono" value="0" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(12)=</label><input type="number" id="sh-12" class="lab-input mono" value="1" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(13)=</label><input type="number" id="sh-13" class="lab-input mono" value="1" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(23)=</label><input type="number" id="sh-23" class="lab-input mono" value="0" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(123)=</label><input type="number" id="sh-123" class="lab-input mono" value="1" style="inline-size:3.2rem"></span>
          <button type="button" class="btn primary" id="shapley-solve-btn">算 Shapley Value 与 Core</button>
        </div>
        <div id="shapley-out" class="state-inspector" aria-live="polite"></div>
      </div>

      <h2>Lab 6：人机对弈 AI 沙盒（Chomp · Toads-and-Frogs · Dots-and-Boxes · 猫鼠追逐）</h2>
      <div id="play-bot-lab"></div>

      <h2>Lab 7：Omnibus 前沿博弈综合沙盒（Penney's Ante · Ulam 谎言二分 · k-Cops 追逃）</h2>
      <div id="omnibus-lab"></div>
    `
  },

  {
    id: "cpp-library",
    num: "27",
    title: "C++20 模板库总览（ACL / hitonanode 风格）",
    badge: "完整可编译库",
    summary: "本仓库 cpp/ 目录下全部 28 个经 clang++ -std=c++20 -Wall -Wextra -Werror 编译并通过单元测试的博弈论头文件索引。",
    keywords: ["C++20", "ACL", "hitonanode", "maspypy", "头文件", "模板", "编译验证"],
    html: () => `
      <div class="chapter-meta">
        <span class="badge level-adv">已通过 clang++ -std=c++20 -Werror 实测</span>
        <span class="badge">目录：<code>/cpp/</code> · 共 28 头文件 + 测试</span>
      </div>
      <h1 id="main-heading" tabindex="-1">ACL / hitonanode 风格 C++20 博弈论模板库</h1>
      <p>
        本站所有代码均已整理为独立头文件存放于仓库 <code>cpp/</code> 目录中，遵循 <strong>AtCoder Library (ACL)</strong> 与 <strong>hitonanode/cplib-cpp</strong> 命名规范（无宏污染、标准库容器、<code>constexpr</code> 友好），涵盖 <em>ONAG</em>、<em>Winning Ways</em> 全四卷、<em>Thomas S. Ferguson</em> 四部分及 CF/AtCoder/洛谷全部 79 道高阶竞赛与原著经典题型，并由 <code>cpp/test_all.cpp</code> 全部编译验证通过。点击下方任意文件名即可<strong>弹窗查看完整源码与一键复制</strong>。
      </p>
      <div class="download-banner">
        <div>
          <strong>完整源码压缩包下载</strong>
          <p style="color:var(--text-secondary)">包含全部 28 个 C++20 头文件与 <code>test_all.cpp</code> 单元测试（<code>cp_game_cpp.zip</code>）</p>
        </div>
        <a class="btn primary" href="./assets/cp_game_cpp.zip" download="cp_game_cpp.zip">⬇ 打包下载全部 C++20 代码 (.zip)</a>
      </div>
      <div class="table-wrap">
      <table>
        <caption>表 27.1：仓库头文件与核心复杂度清单（点击文件名弹窗查看源码）</caption>
        <thead>
          <tr>
            <th scope="col">头文件 / 源码（点击弹窗）</th>
            <th scope="col">核心算法 / 数据结构</th>
            <th scope="col">时间复杂度</th>
          </tr>
        </thead>
        <tbody>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/take_break_sg.hpp">cpp/take_break_sg.hpp</button></td>
            <td>Take-and-Break SG 计算与 Anti-ICG SJ 定理判定</td>
            <td>$O(N^2)$ / $O(N)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/wythoff_fibonacci.hpp">cpp/wythoff_fibonacci.hpp</button></td>
            <td>$64$-bit 精确 Wythoff、$k$-Wythoff 与 Fibonacci Nim</td>
            <td>$O(1)$ / $O(\\log N)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/nimber.hpp">cpp/nimber.hpp</button></td>
            <td>$\\mathbb{F}_{2^{64}}$ <code>Nimber64</code>、$O(1)$ 乘法、逆元、开方、$x^2+x=a$</td>
            <td>构造 $O(2^{16})$，乘法 $O(1)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/nimber_log.hpp">cpp/nimber_log.hpp</button></td>
            <td>$\\mathbb{F}_{2^{64}}^\\times$ Pohlig–Hellman + BSGS + CRT 离散对数</td>
            <td>$O(\\sqrt{p_{\\max}})$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/moore_nim.hpp">cpp/moore_nim.hpp</button></td>
            <td>Moore $\\text{Nim}_k$、Welter's Game（Conway 配对）、Silver Dollar</td>
            <td>$O(n^2)$ / $O(n\\log n)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/game_counting.hpp">cpp/game_counting.hpp</button></td>
            <td>FWT 异或卷积博弈计数与 SG 最终周期探测</td>
            <td>$O(V \\log V)$ / $O(N^2)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/stochastic_game.hpp">cpp/stochastic_game.hpp</button></td>
            <td>有环随机/期望博弈高斯消元线性求解器</td>
            <td>$O(N^3)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/dyadic_rational.hpp">cpp/dyadic_rational.hpp</button></td>
            <td>$63$-bit 定点二进有理数、位运算 $O(1)$ 最简数 $\\{l\\mid r\\}$</td>
            <td>$O(1)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/partizan_solver.hpp">cpp/partizan_solver.hpp</button></td>
            <td><code>NumberAndStar</code> ($a + *b$) 与 DAG 不平等博弈记忆化求解器</td>
            <td>$O(|V| + |E|)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/graph_game.hpp">cpp/graph_game.hpp</button></td>
            <td>一般有向含环图逆推（胜负平、最短胜/最长败步数、最优策略）</td>
            <td>$O(V + E)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/cat_mouse_game.hpp">cpp/cat_mouse_game.hpp</button></td>
            <td>乘积图 $(m,c,t)$ 猫鼠追逐通用求解器</td>
            <td>$O(NM)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/weighted_graph_game.hpp">cpp/weighted_graph_game.hpp</button></td>
            <td>带边权 Min-Max Dijkstra 逆推（ABC261 Ex 范式）</td>
            <td>$O((V + E)\\log V)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/graph_path_game.hpp">cpp/graph_path_game.hpp</button></td>
            <td>多重访问二分图路径博弈（Dinic + 残余网络可达性）</td>
            <td>$O(M\\sqrt{N})$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/green_hackenbush.hpp">cpp/green_hackenbush.hpp</button></td>
            <td>Tarjan 边双缩环（Fusion Principle）+ 树上 Colon Principle</td>
            <td>$O(V + E)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/matrix_game_simplex.hpp">cpp/matrix_game_simplex.hpp</button></td>
            <td>两人零和矩阵博弈（对偶线性规划单纯形法求解）</td>
            <td>Simplex</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/partizan_thermograph.hpp">cpp/partizan_thermograph.hpp</button></td>
            <td>Partizan 唯一正则化简、Thermograph、Cooling/Heating、Thermostrat 与原子权</td>
            <td>状态树精确化简</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/misere_loopy_octal.hpp">cpp/misere_loopy_octal.hpp</button></td>
            <td>Octal 算术周期、Smith 有环 $\\infty(S)$、Plambeck–Siegel 商结构与 Nimstring 求解</td>
            <td>$O(V(V+E))$ / 状态搜索</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/zero_sum_complete.hpp">cpp/zero_sum_complete.hpp</button></td>
            <td>原对偶 Simplex $(p^*,q^*)$、$2\\times n$ 包络、Fictitious Play、Shapley 随机与 Kuhn 树</td>
            <td>Simplex / 值迭代</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/general_sum_coalitional.hpp">cpp/general_sum_coalitional.hpp</button></td>
            <td>IESDS、混合 Nash 支撑集枚举、寡头/谈判、Core、Shapley ($O(n2^n)$) 与 Nucleolus</td>
            <td>$O(n 2^n)$ / 枚举</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/puzzles_solitaire.hpp">cpp/puzzles_solitaire.hpp</button></td>
            <td>Shannon 双生成树开关博弈、Pagoda 钻石棋、DLX 精确覆盖、Game of Life 与 Chomp</td>
            <td>多项式拟阵 / DLX</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/cp_advanced_games.hpp">cpp/cp_advanced_games.hpp</button></td>
            <td>Every-SG、CF455B、<code>XorTrieSG</code>、P3210、AGC048D、P4363、Mousetrap、P2490 等 14 合 1</td>
            <td>$O(n \\log n)$ / $O(2^{n+m})$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/sequence_lemke_recursive.hpp">cpp/sequence_lemke_recursive.hpp</button></td>
            <td>Sequence Form 序列型 LP、Lemke–Howson 双矩阵 Nash、对角/三角/群对称约简、Everett 递归与连续扑克</td>
            <td>LP / Pivoting / Value Iter</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/loopy_partizan_tartan_hackenbush.hpp">cpp/loopy_partizan_tartan_hackenbush.hpp</button></td>
            <td>混合 BRG Hackenbush、Berlekamp 串、过热算子、Col/Snort、Tartan 翻币、Sidling、Sylver、Misère Welter、Epstein、Brussels 与 Hare and Hounds</td>
            <td>精准掩码 DP / 逆推 BFS</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/cp_ultimate_ext.hpp">cpp/cp_ultimate_ext.hpp</button></td>
            <td><code>DPofGamesCounter</code> 自动机计数、<code>MakerBreakerSolver</code> 势能、<code>SegTreeNim</code> $O(\\log N)$ 检索、Pass Nim 与 Zobrist <code>AlphaBetaSearcher</code></td>
            <td>$O(|Q|^3 \\log N)$ / $O(\\log N)$</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/surreal_tree_duels_bargaining.hpp">cpp/surreal_tree_duels_bargaining.hpp</button></td>
            <td>$O(N\\log^2 N)$ 稀疏红蓝树 Hackenbush、<code>u(v)w</code> 超限括号串、Cutcake/纸带 Col、Ferguson 决斗/Blotto/相关均衡 CE/议价/ESS/投票 DP、TTC 与 Richman/Penney/Soldiers</td>
            <td>$O(N \\log^2 N)$ / LP / DP</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/cp_omnibus_algebra_search.hpp">cpp/cp_omnibus_algebra_search.hpp</button></td>
            <td>$\\mathbb{F}_{2^{64}}$ Nimber 行列式（GDOI2022）、补图 DAG $O(N+M)$+区间 mex（NC 15916）、<code>CF1149E</code> 层异或、<code>AGC017D</code> 全根、<code>HDU 6173</code>、<code>CF1527B2</code>、Spencer 谎言二分与 $k$-Cops</td>
            <td>$O(N+M)$ / $O(N^3)$ / BFS</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/cp_matrix_solutions.hpp">cpp/cp_matrix_solutions.hpp</button></td>
            <td>真题矩阵全部 22 道构造/不变量/DP 经典题完整题解（<code>CF794E</code>、<code>CF1451F</code>、<code>CF2006A</code>、<code>AGC010D</code>、<code>AGC029D</code>、<code>AGC043C</code>、<code>ARC087E</code>、<code>ABC278G</code>、<code>P2575</code>、<code>P3480</code>、<code>P4096</code>、<code>HDU 1729</code>、<code>POJ 1704</code> 等）</td>
            <td>$O(N)$ / $O(N^2)$ / DP</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/onag_ww_ferguson_epilogue.hpp">cpp/onag_ww_ferguson_epilogue.hpp</button></td>
            <td><code>CompoundGameEngine</code>（Remoteness/Suspense/Selective）、<code>Tiny/Miny</code> 微小数、Mock Turtles / Acrostic Twins、<code>FoxAndGeeseSolver</code>、Magic 15、Lewthwaite、Latin 方、TU/NTU $\\lambda$-Transfer 与 All-In 扑克终局</td>
            <td>$O(V+E)$ / DP / 二分</td>
          </tr>
          <tr>
            <td><button type="button" class="code-modal-trigger" data-cpp="cpp/test_all.cpp">cpp/test_all.cpp</button></td>
            <td>全部 28 个头文件的单元测试套件（已过 <code>-Werror</code> 与随机对拍）</td>
            <td>本地实测套件</td>
          </tr>
        </tbody>
      </table>
      </div>
      <p>
        本地验证命令：<code>clang++ -std=c++20 -O2 -Wall -Wextra cpp/test_all.cpp -o /tmp/test_all &amp;&amp; /tmp/test_all</code>
      </p>
    `
  }
];
