import { DIAGRAMS } from "./diagrams.js";

export const ICG_CHAPTERS = [
  {
    id: "overview",
    num: "00",
    title: "博弈入门与选题指南",
    summary: "同样是两个人轮流取石子，改一句规则，解法就可能变了。先看谁能走、能走到哪里、怎样才算赢，再决定状态里要记什么。",
    keywords: ["入门", "博弈论", "建模", "选型", "学习路线"],
    html: () => String.raw`
      <h2>试着改一道取石题</h2>
      <p>桌上有 4 颗石子，每回合取 1 或 2 颗，取到最后一颗的人赢。假如你先手，应该取几颗？</p>
      <p>从少往多看。剩 1 颗或 2 颗时可以一次取完。剩 3 颗时，无论取多少，都会给对方一次取完的机会。所以<strong>只取 1 颗，留给对方 3 颗</strong>。对方取 1 颗就回取 2 颗，反过来也一样。</p>
      <details class="checkpoint"><summary>改成取到最后一颗的人输。4 颗时还有必胜走法吗？</summary>
        <p>没有。剩 1 颗时轮到谁谁输。剩 2 颗或 3 颗时可以给对方留 1 颗。回到 4 颗，无论怎么走，对方都可以留 1 颗给你。改变终局的胜负，就得重新推前面的状态。</p>
      </details>
      <p>再改成两堆，每回合只能选一堆取。只知道每一堆单独玩时的胜负还不够。比如两堆各有 1 颗时先手输，两堆分别有 1 和 2 颗时先手赢。这正是 <a href="#sg-algebra">SG 函数</a>要解决的问题。</p>

      <h2>按题目规则选方法</h2>
      <dl class="model-guide">
        <dt>双方走法相同，每步只动一个独立部分</dt>
        <dd>游戏一定结束且无路可走者负时，先算单个局面的 <a href="#sg-algebra">mex 与异或</a>。两堆可以一起取时看 <a href="#classic-models">Wythoff</a>，一次可以动多堆时看 <a href="#moore-welter-misere">Moore Nim</a>。</dd>
        <dt>棋子沿图移动，或者可以删边</dt>
        <dd>点只能使用一次时看 <a href="#bipartite-path">路径与匹配</a>。砍断后悬空部分消失时看 <a href="#green-hackenbush">树上删边</a>。允许重复局面、无限对弈算平局时看 <a href="#cat-and-mouse">胜负逆推</a>。</dd>
        <dt>两个人允许做的事不同</dt>
        <dd>例如一人只能横切，一人只能竖切。先分开记录<a href="#surreal-partizan">左右两方的后继</a>，再看 <a href="#du-surreal-trees-cutcake">Cutcake 与树上模型</a>。</dd>
        <dt>同时选择，或结果带有随机性</dt>
        <dd>一方所得等于另一方所失时，从<a href="#zero-sum-lp">零和收益矩阵</a>开始。随机跳转看<a href="#stochastic-nonzerosum">条件期望</a>。玩家收益各自计算时看<a href="#nash-coalitional-solitaire">纳什均衡与合作</a>。</dd>
        <dt>局面太大，枚举不完</dt>
        <dd>先找<a href="#constructive-modeling">对称性与不变量</a>。还要统计方案、维护区间或搜索下一步时，再看<a href="#cp-ultimate-dp-positional">计数与动态维护</a>。</dd>
      </dl>

      <h2>写代码之前，先验三个小局面</h2>
      <ol>
        <li><strong>空局面。</strong>没有合法操作时，轮到的人赢、输，还是平局？</li>
        <li><strong>只剩一步。</strong>操作之后轮到谁？有些题完成一次得分后还可以继续走。</li>
        <li><strong>两个相同的子局面。</strong>对手能否照搬你的操作？如果一步会同时影响两边，就要重新检查独立性。</li>
      </ol>
      <p>可以到<a href="#/lab/game">博弈实验室</a>试走几步，再去<a href="#problem-index">真题索引</a>按题号或模型找题。</p>
    `
  },

  {
    id: "sg-algebra",
    num: "01",
    title: "从取石子到 SG 函数与 Nim",
    summary: "两堆石子分别有 4 颗和 5 颗。每次选一堆取 1 颗或 2 颗，取到最后一颗的人赢。先手该动哪一堆？先算一堆，再学会把两堆合起来。",
    keywords: ["SG 定理", "Sprague-Grundy", "mex", "Nim", "阶梯 Nim", "反常 Nim", "Anti-Nim", "Misère Nim", "anti_icg_first_wins", "SJ 定理", "Take-and-Break", "Lasker", "HNOI2007", "Strategy Stealing", "Chomp"],
    html: example => String.raw`
      <h2>从空堆往回推</h2>
      <p>每个局面都站在<strong>轮到走的人</strong>这一边看。没有石子时无路可走，记为必败。如果能走到一个必败局面，当前就必胜。只有当所有走法都会把必胜局面交给对方时，当前才必败。</p>
      <p>这样能算出单堆的胜负，但两堆单独都能赢，合起来未必能赢。我们给每个局面多记一个数。把下一步能到达的所有局面的数列出来，从 0 开始找第一个没出现的整数，称为 <strong>mex</strong>。算出的数叫 Sprague–Grundy 值，简称 SG 值。</p>
      <div class="game-demo" data-game-example="sg"></div>
      <p>按开头每次取 1 或 2 颗的规则，空堆没有后继，空集的 mex 是 0。只有 1 颗时只能走到 0，所以 $g(1)=1$。有 2 颗时能走到 0 和 1，所以 $g(2)=2$。有 3 颗时后继的值是 1 和 2，恰好缺了 0，于是 $g(3)=0$。</p>
      <p>把局面记作 $x$，合法操作记作 $x\to y$。将刚才的计算压缩成一行，就是</p>
      $$g(x)=\operatorname{mex}\{g(y)\mid x\to y\}.$$
      <p>若 $g(x)=0$，就没有一步能走到 0。若 $g(x)>0$，至少有一步能走到 0。对照上面的胜负递推，<strong>SG 为 0 当且仅当当前玩家必败</strong>。</p>

      <h2>合并两堆，找到必胜的一步</h2>
      <p>现在回到开头。两堆的 SG 值分别为 1 和 2。每次只动一个独立子局面时，SG 定理告诉我们，总值是按位异或 $1\oplus2=3$。先手要把这个值变成 0。</p>
      <ol>
        <li>保留第一堆的值 1，第二堆也得变成 1，才能互相抵消。</li>
        <li>从第二堆取 1 颗，得到 $(4,4)$。两堆的 SG 值都是 1，总值变成 0。</li>
        <li>这里还可以直接验证。以后对方从哪一堆取，你都从另一堆取同样多，最后两堆会在你走完时一起变空。</li>
      </ol>
      <details class="derivation"><summary>为什么异或对任意个独立子局面都成立？</summary>
        <p>设各分量的值为 $g_i$，异或为 $X$。为了证明总局面的 mex 是 $X$，只要证明一步不能得到 $X$，而所有小于 $X$ 的非负数都能得到。</p>
        <p>一次操作只改变一个 $g_i$，由 mex 的定义，它不能变到原值，所以异或一定变化。再任选 $0\le t&lt;X$，看 $X$ 与 $t$ 不同的最高位。这一位上 $X$ 是 1，必有一个 $g_i$ 也为 1。令 $g_i'=g_i\oplus X\oplus t$，则 $g_i'&lt;g_i$。由 mex 的定义，一定能走到这个值，总异或恰为 $t$。</p>
        <p>从空局面起按后继先于前驱的顺序归纳即可。取 $t=0$ 就得到了找必胜走法的方法。</p>
      </details>
      <aside class="lesson-note"><strong>使用条件</strong>　两人轮流行动，在同一局面下走法相同，游戏一定结束，无路可走者负。合并时每步只操作一个独立分量。允许一直绕圈时，改看<a href="#cat-and-mouse">有环图逆推</a>。</aside>

      <h2>允许拆堆时，先异或再取 mex</h2>
      <p>普通 Nim 可以从一堆中取走任意正数颗，因此 $g(n)=n$。Lasker’s Nim 又多了一种操作，可把一堆拆成两堆非空的石子。<strong>同一步产生的两堆要一起算，而不同走法是备选项。</strong></p>
      <p>例如 3 颗时，直接取石能得到的值是 0、1、2。拆成 1 和 2 还能得到 $1\oplus2=3$。所以 $g(3)=4$。轮到 4 颗时，直接取石能得到 0、1、2、4，拆成两堆只多出 5 和 0，因此 $g(4)=3$。</p>
      <p><code>compute_take_break_sg</code> 返回下标 $0$ 到 $n$ 的表。第一个回调返回取完后<strong>剩余</strong>的堆大小，第二个回调返回拆出的数对。所有新堆都要小于原堆。下面枚举的走法总数为 $O(n^2)$，表与标记数组占 $O(n)$ 空间。</p>
      ${example("从合法走法生成 SG 表", {take_break_sg: "取石与拆分"}, `
// 取走正数颗，返回所有可能的剩余堆大小。
auto take = [](int n) {
    return std::views::iota(0, n);
};
// 也允许把整堆分成两堆，每种大小组合只保留一次。
auto split = [](int n) {
    std::vector<std::pair<int, int>> moves;
    for (int x = 1; x <= n / 2; ++x) moves.emplace_back(x, n - x);
    return moves;
};
auto sg = cp::compute_take_break_sg(8, take, split);
assert(sg[3] == 4 && sg[4] == 3);`)}
      <p>在 HNOI 2007《分裂游戏》中，一颗豆子从瓶 $i$ 消失，在 $i&lt;j\le k$ 的两个位置各生成一颗。可以从最后一个瓶子向前算，每种走法贡献 $g(j)\oplus g(k)$。同一个瓶子里有偶数颗豆子时，它们的贡献全部抵消。</p>

      <h2>反常 Nim 的最后一步</h2>
      <p>每步从一堆里取走任意正数颗石子，取走最后一颗的人输。把至少有 2 颗的堆叫作<strong>大堆</strong>。设有 $k$ 个单石堆，所有堆大小的异或和为 $X$。空堆可以忽略。</p>
      <ul>
        <li><strong>没有大堆。</strong>只剩 $k$ 步。$k$ 为偶数时先手赢，包括空局面。这时 $X=k\bmod 2$，所以判 $X=0$。</li>
        <li><strong>恰有一个大堆 $x$。</strong>先手总能赢。若 $k$ 为奇数，就取空大堆。若 $k$ 为偶数，就把大堆留到只剩 1 颗。两种走法都给对方留下奇数个单石堆。</li>
        <li><strong>至少两个大堆。</strong>按普通 Nim 判断，$X\ne 0$ 时先手赢。此时可以选一堆取石，让异或和变成 0。</li>
      </ul>
      <h3>为什么代码只判断有没有大堆？</h3>
      <p>恰有一个大堆时，$X=x\oplus(k\bmod 2)$。单石堆只能改变最低位，而 $x\ge 2$ 至少有一个更高位为 1。例如大堆有 5 颗，二进制是 $101$，与任意多个 $001$ 异或后只能得到 $101$ 或 $100$，都非零。</p>
      <aside class="lesson-note"><strong>能合并的是胜负判断。</strong>一个大堆时 $X\ne 0$ 恒成立，所以代码把它与多个大堆合并。实际取法仍要分开。例如 $(2,1,1)$ 应走到 $(1,1,1)$。若为了异或归零而取空大堆，就会把必胜的 $(1,1)$ 交给对方。</aside>
      <details class="derivation"><summary>至少两个大堆时，为什么可以放心把异或和变成 0？</summary>
        <p>每步只能动一堆，所以至少还剩一个大堆。刚才已经证明，恰好一个大堆时异或和必非零。因此你把异或和变成 0 后，留给对方的局面仍有至少两个大堆。</p>
        <p>对方把某堆从 $a$ 减到 $b$ 后，异或和从 0 变成 $a\oplus b\ne 0$。如果还有至少两个大堆，你就再次把异或和变成 0。石子总数不断减少，最终一定是对方先留下恰好一个大堆，轮到你决定单石堆数的奇偶性。</p>
        <p>例如你把 $(4,3,1)$ 走成 $(2,3,1)$，此时 $2\oplus 3\oplus 1=0$。若对方走成 $(2,1,1)$，你就留下 $(1,1,1)$，让对方拿最后一颗。</p>
      </details>
      ${example("三种局面，两种胜负判断", {take_break_sg: "取石与拆分"}, `
// 没有大堆，三个单石堆，先手输。
assert(!cp::anti_icg_first_wins({1, 1, 1}));
// 一个大堆，先手把 2 减到 1 即可赢。
assert(cp::anti_icg_first_wins({2, 1, 1}));
// 两个大堆，异或和为 0，先手输。
assert(!cp::anti_icg_first_wins({2, 3, 1}));`)}
      <details class="checkpoint"><summary>能把任意游戏的普通 SG 值传给反常 Nim 判定吗？</summary>
        <p>先看三个局面。终点 $T$ 无路可走，$A$ 只能走到 $T$，$B$ 可以走到 $A$ 或 $T$。再加一个只能走到 $B$ 的起点 $C$。按普通规则算，$T,A,B,C$ 的 SG 值依次为 $0,1,2,0$。</p>
        <p>按反常规则，$T$ 直接赢，$A$ 输，$B$ 可以走到 $A$ 而赢，$C$ 被迫交出 $B$ 而输。$T$ 和 $C$ 的普通 SG 值相同，反常胜负却相反。<code>anti_icg_first_wins</code> 只能用于普通反常 Nim 或另有证明满足同一判据的模型。</p>
      </details>

      <h2>两种不必枚举整张图的证明</h2>
      <h3>阶梯 Nim 只看奇数层</h3>
      <p>树根深度为 0，每步把某个非根节点上的任意正数颗石子移到父节点。只异或奇数深度的石子数。若异或非零，按 Nim 的办法从一个奇数层节点向上移，使异或归零。</p>
      <p>归零后，若对方从奇数层移出石子，就按普通 Nim 回应。若从偶数层移到奇数层，就将这批石子再上移一层，恢复奇数层的原状。石子的深度总和严格下降，回应不可能无限继续。</p>
      <h3>Chomp 的策略窃取</h3>
      <p>矩形巧克力的左上格有毒。每步选一格，吃掉它以及它右下方的整块矩形，吃到毒格的人输。只要初始不止一格，先手可以先试想只吃掉右下角。</p>
      <p>如果这个开局会输，对方就有一个必胜回应。可这个回应必然连右下角一起吃掉，先手完全可以从原局面直接走这一步。这证明先手有必胜策略，但还没给出任意矩形的具体首步。</p>
      ${DIAGRAMS.staircaseAndChomp()}
      <p class="lesson-ref">延伸阅读　<a href="https://oi-wiki.org/math/game-theory/impartial-game/">OI Wiki · 公平组合游戏</a>　<a href="https://cp-algorithms.com/game_theory/sprague-grundy-nim.html">Sprague–Grundy 定理与 Nim</a></p>
    `
  },

  {
    id: "classic-models",
    num: "02",
    title: "两堆等量取与斐波那契取石",
    summary: "Wythoff 允许一次动两堆，Fibonacci Nim 限制下一步能取多少。前者要找一对数的规律，后者要把取石上限也记入状态。",
    keywords: ["Wythoff", "Beatty", "Rayleigh", "Fibonacci Nim", "Zeckendorf", "k-Wythoff", "黄金分割"],
    html: example => String.raw`
      <h2>Wythoff 的必败点怎样排出来</h2>
      <p>每次可以从一堆任取正数颗，或从两堆各取相同的正数颗，无路可走者负。把较小的一堆放在前面。$(1,2)$ 为什么必败？若只动一堆，对方得到一个空堆或两个相等的堆，一步就能清空。两堆各取 1 颗也会让对方取完。</p>
      <p>用 $m$ 表示两堆的差。等量取会保持这个差，所以同一条对角线上至多有一个必败点。单独取一堆会保留另一堆的大小，所以不同必败点也不能共用同一个堆大小。</p>
      <div class="table-wrap"><table class="numeric">
        <thead><tr><th>差 $m$</th><th>0</th><th>1</th><th>2</th><th>3</th><th>4</th></tr></thead>
        <tbody><tr><td>小堆 $a_m$</td><td>0</td><td>1</td><td>3</td><td>4</td><td>6</td></tr>
        <tr><td>大堆 $b_m$</td><td>0</td><td>2</td><td>5</td><td>7</td><td>10</td></tr></tbody>
      </table></div>
      <p>每次让 $a_m$ 取前面两行都未出现的最小非负整数，令 $b_m=a_m+m$。例如差为 2 时，0、1、2 已被用过，所以填入 $(3,5)$。</p>
      <details class="derivation"><summary>怎样保证其他局面一定能走进这张表？</summary>
        <p>设当前是 $(a,b)$，差为 $m$。若 $a>a_m$，两边同时减少 $a-a_m$ 即可。若 $a&lt;a_m$，则 $a$ 早已在某对 $(a_i,b_i)$ 里出现过，且 $i&lt;m$。</p>
        <p>若 $a=a_i$，把 $b$ 减到 $b_i$。若 $a=b_i$，把 $b$ 减到 $a_i$，再交换顺序即可。两种情况都只动一堆。这就同时证明了表内互不可达和表外一定可达。</p>
      </details>
      <p>Beatty 互补定理给出闭式。取 $\varphi=(1+\sqrt5)/2$，由于 $1/\varphi+1/\varphi^2=1$，正整数在这两列中恰好各出现一次，且两列的差正好是 $m$。</p>
      $$a_m=\lfloor m\varphi\rfloor,\qquad b_m=a_m+m.$$
      <details class="checkpoint"><summary>从图中的 (4,5) 出发，有哪一步能赢？</summary>
        <p>把 4 减到 3，得到 $(3,5)$。也可以从两堆各取 3 颗，得到 $(1,2)$。必胜走法可能有多种。</p>
      </details>

      <h2>大整数判定和 K 阶规则</h2>
      <p>保留单堆取法，另允许同时从两堆各取正数颗，取量之差的绝对值小于 $K$。普通规则就是 $K=1$。此时必败点的差为 $Km$，小堆是 $\lfloor m\alpha\rfloor$，其中</p>
      $$\alpha=1+\frac{\sqrt{K^2+4}-K}{2}.$$
      <p>直接用浮点数下取整，在大数接近整数边界时会出错。先排除差不能被 $K$ 整除的情况，再设 $m=(b-a)/K$，$x=a-m$，$y=b-m$。因为 $m(\alpha-1)$ 是方程 $t(t+Km)=m^2$ 的非负根，检查相邻两个整数就够了。</p>
      $$x\ge0,\quad xy\le m^2&lt;(x+1)(y+1).$$
      <p>模板用 <code>__int128</code> 计算乘积。两个 <code>is_*_losing</code> 函数返回真都表示<strong>先手必败</strong>，空局面 $(0,0)$ 也包含在内。</p>

      <h2>Fibonacci Nim 先找最小的一项</h2>
      <p>只有一堆。先手第一次不能取完，以后每次最多取上一次取量的两倍。设 $z(n)$ 为把 $n$ 拆成互不相邻的斐波那契数之后的最小项，数列从 1、2、3、5、8 开始。每次减去不超过剩余数的最大一项，就能得到这份 Zeckendorf 分解。</p>
      <p>例如 $12=8+3+1$，先取 1 颗。剩下 11 颗，对方最多取 2 颗，达不到 $z(11)=3$。如果对方取 2 颗，你就从 $9=8+1$ 中取 1 颗，留给对方 8 颗和上限 2。</p>
      ${DIAGRAMS.wythoffAndFib()}
      <details class="derivation"><summary>为什么取量上限小于最小项时一定会输？</summary>
        <p>按剩余石子数归纳。如果允许取 $z(n)$ 颗，就取这一项。要么直接结束，要么下一项与它至少隔一个下标，因此大于它的两倍，轮到对方时上限不够。</p>
        <p>反过来，若取了 $t&lt;z(n)=F_j$，只需证明 $z(n-t)\le 2t$，对方就能使用上面的策略。大项不受影响，只需考虑 $F_j-t$。$j=2$ 时直接验证。若 $j\ge3$ 且 $t\ge F_{j-2}$，余量至多 $F_{j-1}\le2t$。</p>
        <p>否则 $F_j-t=F_{j-1}+(F_{j-2}-t)$，括号内的最大项至多为 $F_{j-3}$。两部分可以直接拼接，最小项在括号内，递归减小 $j$ 即可。</p>
      </details>
      <p>首步上限是 $n-1$。当 $n$ 本身是斐波那契数时，唯一的分解项取不了。<code>fibonacci_nim_winning_move</code> 这时返回 0，其他正数局面返回最小必胜首取量。时间 $O(\log n)$，额外空间 $O(1)$。</p>
      ${example("判定必败局面与必胜首步", {wythoff_fibonacci: "两堆取石与斐波那契"}, `
// 普通规则包含空局面。K 阶规则允许两堆的取量之差小于 K。
assert(cp::is_wythoff_losing(0, 0));
assert(cp::is_wythoff_losing(3, 5));
assert(cp::is_k_wythoff_losing(1, 4, 3));

// 12 = 8 + 3 + 1，最小必胜首步取 1。13 本身是斐波那契数。
assert(cp::fibonacci_nim_winning_move(12) == 1);
assert(cp::fibonacci_nim_winning_move(13) == 0);`)}
    `
  },

  {
    id: "bipartite-path",
    num: "03",
    title: "二分图路径博弈与最大匹配",
    summary: "棋子每步走到一个没去过的相邻点，无路可走者负。若起点可以任选，怎样一次找出所有能让先手赢的点？",
    keywords: ["二分图博弈", "最大匹配", "König", "残余网络", "maspypy", "graph_path_game", "CCPC长春"],
    html: example => String.raw`
      <h2>先走一遍三点路径</h2>
      <p>把三个点连成 $0$—$1$—$2$，起点也算访问过。若从中点 1 出发，第一步走到任一端点，对方就被堵死。从 0 出发则只能走到 1，对方走到 2 后获胜。从 2 出发同理。</p>
      <p>这条路径的最大匹配有两种，选 $(0,1)$ 或选 $(1,2)$。恰好只有中点被两种匹配都覆盖。只查看算法随手找到的一个最大匹配，会把某个端点也误判为必胜。</p>

      <h2>把必胜条件变成删点判定</h2>
      <p>记 $\nu(G)$ 为最大匹配的边数。<strong>先手从 $s$ 出发必胜，当且仅当每个最大匹配都覆盖 $s$。</strong>等价地，删去 $s$ 后匹配数下降 1。</p>
      <ol>
        <li><strong>存在没覆盖 $s$ 的最大匹配。</strong>先手走一步，后手就沿匹配边回应。若某次先手抵达一个未匹配点，走过的路径就连接了两个未匹配点，匹配边和非匹配边交替出现。把路径上的边反选，匹配数会增加 1，与最大性矛盾。</li>
        <li><strong>所有最大匹配都覆盖 $s$。</strong>任选一个最大匹配，先手沿匹配边 $(s,t)$ 走到 $t$。此后不能返回 $s$，相当于把 $s$ 从图里删掉。去掉这条边后的匹配仍是剩余图的最大匹配，而且没有覆盖 $t$。对方恰好面对上一种必败局面。</li>
      </ol>
      <p>配对回应不会走回旧点。除起点外，已经走完的每一对都恰好是匹配中的一条边，新到的点不可能再与这批点匹配。</p>
      <aside class="lesson-note">上面的证明对一般无向图也成立。下面的网络流实现要求图能二染色。若允许回到已访问的点，又没有访问次数限制，应先看<a href="#cat-and-mouse">有环图逆推</a>。</aside>

      <h2>用一次最大流处理所有起点</h2>
      <p>点 $u$ 最多可访问 $c_u$ 次时，可以想象把它拆成 $c_u$ 个副本，原来相邻的点之间连上所有副本对。访问一次就用掉一个副本。某个起点必胜，等价于它的所有副本在每个最大匹配里都被用满。</p>
      <p>不必真的拆点。把二分图分成左右两部，源点连左部、右部连汇点，容量均为对应点的访问上限。每条原边从左连到右，容量取左端上限即可，因为这就是该端最多能送出的流量。</p>
      ${DIAGRAMS.bipartiteMaxFlow()}
      <p>最大流结束后，在残量网络中做两次遍历。</p>
      <ul>
        <li>从源点沿残量边正向走。能到达的左点可以在某个最大流里留出一个名额。</li>
        <li>从汇点沿残量边反向走。能到达的右点同样可以留出名额。</li>
      </ul>
      <details class="derivation"><summary>为什么能到达就可以换出一个名额？</summary>
        <p>看左点 $u$。若源点到 $u$ 的边没满，已经有空位。否则，沿一条残量路径从源点走到 $u$，再沿 $u$ 到源点的反向边返回。给这个环增广 1 单位，不改变总流量，却让 $u$ 少用一个名额。</p>
        <p>反过来，两个等值整数流的差能分解为残量环。若另一个最大流让 $u$ 少用一个名额，必有一个环经过这条返回源点的反向边，去掉它就是所需路径。右部对称。</p>
      </details>
      <p><code>winning_starts(cap)</code> 按 0 基编号升序返回容量为正且不能留出名额的点。总开销是一次最大流加 $O(V+E)$ 的遍历。只有单位容量匹配网络才直接使用常见的 $O(E\sqrt V)$ 匹配复杂度估计。</p>
      ${example("找出所有必胜起点", {graph_path_game: "二分图路径"}, `
// 编号从 0 开始，三点的访问容量都为 1。
cp::GraphPathGame g(3);
g.add_edge(0, 1);
g.add_edge(1, 2);
auto starts = g.winning_starts({1, 1, 1});
assert(starts == std::vector<int>{1}); // 两种最大匹配都经过中点。`)}
      <details class="checkpoint"><summary>把中点的访问上限改成 2，哪些起点必胜？</summary>
        <p>三个点都必胜。中点拆成两个副本后，两端可以各匹配一个副本，四个点全部被用满。实际从 0 走，路径为 0、1、2、1，恰好是先手走最后一步。</p>
      </details>
      <p class="lesson-ref">延伸阅读　<a href="https://oi-wiki.org/math/game-theory/impartial-game/">OI Wiki · 二分图博弈</a>　<a href="https://maspypy.github.io/library/game/graph_path_game.hpp">maspypy · Graph Path Game</a></p>
    `
  },

  {
    id: "nimber-field",
    num: "04",
    title: "翻硬币与尼姆乘法",
    summary: "一个矩形操作同时翻转四个角。能不能只给每个格子算一个数，最后把所有正面格子的贡献异或起来？先从一排硬币开始。",
    keywords: ["Nim积", "Nimber", "Tartan", "Turning Corners", "Fermat 2-power", "hitonanode", "maspypy", "HDU 6173"],
    html: example => String.raw`
      <h2>先算只有一枚正面的局面</h2>
      <p>位置从 0 开始。每步选一枚正面硬币 $x$，把它翻成反面，同时翻转一枚位置更小的硬币 $a$。左边那枚原来朝哪一面都可以。若只有位置 $x$ 朝上，一步之后就只有 $a$ 朝上。于是 $g(0)=0$，而 $g(x)$ 是 $0$ 到 $x-1$ 的 mex，恰好等于 $x$。</p>
      <p>若 1、2、3 三枚都朝上，总贡献为 $1\oplus2\oplus3=0$。翻 3 和 1 时，两枚都变成反面，只剩 2。原来的总值也恰好异或了 $3\oplus1$。这说明就算一次翻掉了两个正面，按位异或仍然能记录变化。</p>
      <details class="derivation"><summary>多个正面为什么可以这样合并？</summary>
        <p>把所有正面的单点值异或成 $X$。翻转一组位置，会把这些位置的值各异或一次，与原来朝哪面无关。每次操作的最高位置必须朝上，能连带翻转的较低位置只由它决定。</p>
        <p>单点 mex 保证一步不会保持 $X$。要得到任意 $t&lt;X$，按<a href="#sg-algebra">异或的最高位证明</a>选出一枚正面，让连带翻转的位置贡献目标单点值即可。若规则还要求较低位置必须朝上，这一步就可能不合法。</p>
      </details>

      <h2>从四角翻转推到尼姆积</h2>
      <p>二维棋盘上，选一个正面格 $(x,y)$ 做矩形右下角。再选 $a&lt;x$、$b&lt;y$ 作为左上角坐标，四个角全部翻面。单个正面的一次后继由其余三个角组成，把这三个角的 SG 值异或，记为 $s_{a,b}$。对所有选法取 mex，就得到了尼姆乘法的递推。</p>
      $$\begin{aligned}
      s_{a,b}&amp;=g(a,b)\oplus g(a,y)\oplus g(x,b),\\
      g(x,y)&amp;=\operatorname{mex}\{s_{a,b}\mid a&lt;x,\ b&lt;y\}\\
      &amp;=x\otimes y.
      \end{aligned}$$
      <p>坐标从 0 开始，所以边界格不能作为右下角，值都为 0。沿着第一行或第一列往外推，得到 $1\otimes y=y$。再看 $(2,2)$ 的四个选择。</p>
      <div class="table-wrap"><table class="numeric">
        <thead><tr><th>左上角</th><th>三个角的异或</th><th>结果</th></tr></thead>
        <tbody><tr><td>$(0,0)$</td><td>$0\oplus0\oplus0$</td><td>0</td></tr>
        <tr><td>$(0,1)$</td><td>$0\oplus0\oplus2$</td><td>2</td></tr>
        <tr><td>$(1,0)$</td><td>$0\oplus2\oplus0$</td><td>2</td></tr>
        <tr><td>$(1,1)$</td><td>$1\oplus2\oplus2$</td><td>1</td></tr></tbody>
      </table></div>
      <p>后继值中最小的缺失数是 3，所以 $2\otimes2=3$。多枚正面时，先对每枚的两个坐标做尼姆乘法，再把结果异或。若两个一维翻转规则分别选出位置集合，二维操作翻转它们的笛卡尔积，这种分解称为 Tartan 乘积。</p>
      ${DIAGRAMS.turningCorners()}
      <h2>在 C++ 里区分和与积</h2>
      <p><code>cp::Nimber64</code> 用 64 位无符号整数编码尼姆数。加减都是异或，乘法遵守分配律。实现把每个因子拆成 8 个字节，首次使用时建表，之后至多组合 64 对字节贡献。<code>val()</code> 取出编码。</p>
      <p>可用 $F=2^{2^k}$ 验算小表。若 $0\le x&lt;F$，则 $x\otimes F=xF$，而 $F\otimes F=F\oplus(F/2)$。例如 $4\otimes4=6$。</p>
      ${example("合并尼姆游戏的和与积", {nimber: "尼姆数"}, `
using N = cp::Nimber64;
N a(2), b(3);
// 和游戏对应异或，积游戏使用尼姆乘法。
assert((a + b).val() == 1);
assert((a * a).val() == 3);
assert((a * b).val() == 1);`)}
      <details class="checkpoint"><summary>只有 (2,2) 与 (1,3) 两枚朝上，先手能赢吗？</summary>
        <p>两个单点值都是 3，异或为 0，先手必败。直接用普通乘法会算成 $4\oplus3$，结论恰好相反。</p>
      </details>
      <p class="lesson-ref">相关实现　hitonanode 的字节分块思路与 maspypy 的尼姆数模板。求根可继续读<a href="#nimber_quadratic">尼姆数二次方程</a>。</p>
    `
  },

  {
    id: "green-hackenbush",
    num: "05",
    title: "绿色砍枝博弈与缩环",
    summary: "在一张无向图上，每次删一条边，再移除所有与地面断开的部分。先手能不能赢？先把一根树枝看成一堆石子，再处理图中的环。",
    keywords: ["Green Hackenbush", "Colon", "Fusion", "树上删边", "AGC017", "Tarjan", "边双连通分量"],
    html: example => String.raw`
      <h2>一根树枝为什么等价于一堆石子</h2>
      <p>从地面向上排成一条长为 3 的链。砍底边会整条消失，砍中间剩 1 条边，砍顶边剩 2 条边。能到达的长度正好是 0、1、2，所以这根链与 3 颗石子的 Nim 堆等价。长度为 $k$ 时同理。</p>
      <p>同一节点上分出的几根树枝彼此独立，贡献要异或。如果整棵子树下方还接着一条边，砍这条边会清空整棵子树。竹竿替换原理（Colon Principle）允许先把子树换成等值的链，然后把链长加 1。</p>
      $$g(u)=\bigoplus_{v\ \text{是}\ u\ \text{的孩子}}(g(v)+1).$$
      <p>这里的 $g(u)$ 不含 $u$ 连到父亲的那条边。叶子的值为 0。比如根节点有两根长为 1 的树枝，它们的值是 $1\oplus1=0$。若在分叉处下面再接一条边通往地面，整棵树的值就变成 $0+1=1$。</p>
      <details class="derivation"><summary>为什么可以直接给子树的值加 1？</summary>
        <p>设原游戏的值为 $s$。给它加一条统一的底边后，可以砍底边走到 0，也可以在原游戏中行动。按边数归纳，后一类后继的值都比原先多 1。原先的后继包含 0 到 $s-1$，且缺少 $s$。现在加上砍底边，恰好包含 0 到 $s$，且缺少 $s+1$。</p>
      </details>
      <h2>有环时，先找出桥</h2>
      <p>三角形的一角接地，砍掉一条边后，剩下的边可能仍与地面连通。此时直接做树形递推会重复计算同一条边。绿色砍枝博弈的融合原理（Fusion Principle）允许把同一环上的顶点合并，保留所有边，环内边因此变成自环。</p>
      <ol>
        <li>若有多个接地点，把它们看作同一个根。只遍历能从根到达的部分。</li>
        <li>沿桥切开图，缩起每个边双连通分量。每条分量内部边变成一个可以单独删掉的自环，值为 1。所有自环异或后，只需保留内部边数的奇偶性。</li>
        <li>桥连接各分量形成一棵树。每个节点从自身的奇偶值开始，逐一异或孩子的值加 1。</li>
      </ol>
      ${DIAGRAMS.hackenbushFusion()}
      <p>图中的两只“脚”接在同一地面上。屋身和屋顶共有 5 条内部边，缩点后贡献 1。屋顶上竖起的那一条边是桥，又贡献 1，所以整局的值为 $1\oplus1=0$。</p>
      <h2>核对实现的边界</h2>
      <p><code>GreenHackenbush</code> 的顶点从 0 开始，<code>grundy()</code> 默认以 0 接地，多个接地点用 <code>grundy(grounds)</code>。允许重边和自环。找桥时只跳过进入当前点的那条边，不能把所有连向父节点的边都跳过。时间和空间均为 $O(V+E)$。</p>
      ${example("求带环绿色砍枝游戏的 SG 值", {green_hackenbush: "绿色砍枝"}, `
// 0 为地面，三条边形成一个奇环。
cp::GreenHackenbush g(3);
g.add_edge(0, 1);
g.add_edge(1, 2);
g.add_edge(2, 0);
assert(g.grundy() == 1);`)}
      <details class="checkpoint"><summary>只有两个点，地面和另一个点之间有两条平行边，结果是什么？</summary>
        <p>任意删一条，另一条都还接地。先手只能留下最后一条给对方，所以先手必败。两条边在同一个分量内，偶数条边的贡献为 0。</p>
      </details>
      <aside class="lesson-note">这里每条边双方都能删除。若左右玩家只能删各自颜色的边，需改用<a href="#mixed-hackenbush-tartan-loopy">混色砍枝博弈</a>的规则。</aside>
      <p class="lesson-ref">延伸阅读　Thomas S. Ferguson，《Game Theory》第一部分第 6 节，绿色砍枝博弈。</p>
    `
  }
];
