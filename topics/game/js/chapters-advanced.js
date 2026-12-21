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
      <div class="table-wrap">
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
      </div>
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

namespace cp {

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
            for (int x : v) if (x == m) ++m; else if (x > m) break;
            return m;
        };
        int lm = mex(lb), rm = mex(rb);
        if (xl < xr) return {true, NumberAndStar(D::simplest(xl, xr, lm == 0, rm == 0), 0)};
        if (xl == xr && lm == rm) return {true, NumberAndStar(xl, lm)};
        return {false, NumberAndStar(0, 0)};
    }
};

} // namespace cp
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
      <div class="table-wrap">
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
      </div>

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
#include "graph_game.hpp"
namespace cp {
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
                        for (int nc : g[c]) if (cat_can_enter_hole || nc != hole) game.add_edge(s, state_id(m, nc, 0));
                    }
                }
            }
        }
        game.solve(forced);
    }

    int state_id(int mouse, int cat, int turn) const noexcept { return ((mouse * n + cat) << 1) | turn; }
};

} // namespace cp
      `)}

      ${renderCodeBlock("cpp/weighted_graph_game.hpp (Min-Max Dijkstra for ABC261 Ex)", `
#pragma once
#include <cassert>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace cp {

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
                else if (t == 1) dp[s] = 0;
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

} // namespace cp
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

namespace cp {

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
        for (int j = 0; j < n; ++j) if (tab[m][j] < -EPS && (col == -1 || tab[m][j] < tab[m][col])) col = j;
        if (col == -1) break;
        int row = -1;
        double best_ratio = std::numeric_limits<double>::infinity();
        for (int i = 0; i < m; ++i) if (tab[i][col] > EPS) {
            double r = tab[i][n] / tab[i][col];
            if (r < best_ratio) { best_ratio = r; row = i; }
        }
        if (row == -1) break;
        double piv = tab[row][col];
        for (int j = 0; j <= n; ++j) tab[row][j] /= piv;
        for (int i = 0; i <= m; ++i) if (i != row && !(std::abs(tab[i][col]) < EPS)) {
            double f = tab[i][col];
            for (int j = 0; j <= n; ++j) tab[i][j] -= f * tab[row][j];
        }
    }
    double max_sum_y = tab[m][n];
    return 1.0 / max_sum_y - shift;
}

} // namespace cp
      `)}
    `
  }
];
