// Each independent snippet contains one guarded block per dependency, in order.
function combineHeaders(sources, compact = true) {
  const blocks = new Map(),
    includes = new Set();
  for (const raw of sources) {
    const source = raw.replace(/\r\n/g, "\n");
    const re = /^#ifndef (CP_DP_\w+_HPP)\n#define \1\n([\s\S]*?)^#endif\n/gm;
    if (source.replace(re, "").trim() || !source.trim())
      throw Error("无法识别头文件");
    for (const [, key, text] of source.matchAll(re)) {
      if (blocks.has(key) && blocks.get(key) !== text)
        throw Error("依赖版本冲突，请刷新页面");
      blocks.set(key, text);
    }
  }
  const bodies = [];
  for (const text of blocks.values()) {
    const body = text
      .replace(/^#include <[^>]+>$/gm, (line) => {
        includes.add(line);
        return "";
      })
      .trim()
      .replace(/^namespace cp \{\n/, "")
      .replace(/\n\} \/\/ namespace cp$/, "");
    bodies.push(
      compact
        ? body
            .replace(/\/\/[^\n]*/g, "")
            .split("\n")
            .map((x) => x.trimEnd())
            .filter(Boolean)
            .join("\n")
        : body,
    );
  }
  const code =
    [...includes].sort().join("\n") +
    "\n\nnamespace cp {\n" +
    bodies.join("\n\n") +
    "\n} // namespace cp\n";
  return {
    code,
    names: [...blocks.keys()].map((k) => k.slice(6, -4).toLowerCase()),
  };
}
const api = {
  linear2: [
    "Linear2<T> / LinearSum2<T> / FlipProduct2<T>",
    "列向量，f*g 表示先 g 后 f。两个配套接口可传给 cp_ds 的 LazySegTree，分别维护区间向量和与可翻转的复合变换。",
  ],
  deletion_step: [
    "deletion_step<N,T=int>(next, price=1)",
    "构造单个字符的最小费用矩阵。next(i) 返回保留后状态，−1 表示禁止。删除费用非负。与 cp_ds 的 MinPlus<N,T> 配合使用。",
  ],

  lis_profile: [
    "lis_profile(a, queries={}, strict=true)",
    "left 和 right 含当前位置。kind 的 0、1、2 表示从不出现、可选、必选。answers 按独立询问 (下标, 新值) 的输入顺序给出答案。",
  ],
  fill_lis: [
    "fill_lis(a, pool, hole)",
    "原地填充 a 中所有等于 hole 的位置。候选数量须足够。返回一条最长严格递增子序列的下标，额外记录最多 kn 位。",
  ],

  sparse_knapsack: [
    "SparseKnapsack<W,T>(capacity, record=false)",
    "once(w,v) 加入单件。best(limit) 查不超过给定重量的最大收益。开启记录后用 chosen(limit) 返回从 0 开始的物品编号。",
  ],
  mitm_knapsack: [
    "mitm_knapsack(capacity, items[, &chosen])",
    "每件为 (重量, 价值)，重量非负，支持空选、零重与负收益。可还原物品编号。",
  ],
  coupon_knapsack: [
    "coupon_knapsack<T>(parent, price, discount)",
    "返回恰买 0 到 n 件的最低费用。根编号 0，父编号小于子编号。折后价为原价减优惠额。",
  ],
  descendant_dp: [
    "descendant_dp<T, Bag>(parent, order, query, insert)",
    "按父先子后顺序的逆序计算。query(v, bag, empty) 只看到真后代，insert(bag, v, dp[v]) 可重复用于搬移。",
  ],
  terminal_cut: [
    "terminal_cut(parent, marked, vertex, edge)",
    "根编号 0，父编号小于子编号。edge[i] 对应父边，负费用禁止操作。无解返回 −1。",
  ],
  virtual_separator: [
    "virtual_separator(tree, keys)",
    "传入已预处理的 cp_graph HLD。删除最少非关键点，重复编号自动去重，无解返回 −1。",
  ],

  offline_cht: [
    "OfflineCHT(slopes, points, mode, ranges).argmin(b, first=0)",
    "QueryRanges 限制每次查询的直线编号，LineRanges 限制每条线的查询编号。跳过编号小于 first 的线，无解返回 −1。",
  ],
  max_length_partition: [
    "max_length_partition(a, k, cuts=nullptr)",
    "恰分 k 段，最小化段长乘最大值之和。可返回含 0 和 n 的边界。乘积、截距与答案须在 long long 范围内。",
  ],
  window_partition: [
    "window_partition<T>(n, k, cost, cuts=nullptr, better={})",
    "要求每层最左最优切点不降。cost(l,r) 可移动共享窗口，默认求最小，传 std::greater<T>{} 求最大。",
  ],
  occurrence_cost: [
    "OccurrenceCost(a, metric)(l, r)",
    "半开区间，支持 Pairs 等值对数、Distinct 不同数、Span 各值跨度之和。允许任意 int 标签。",
  ],
  independent_path: [
    "independent_path(a)",
    "返回最大权值与选中下标，允许空选。",
  ],
  grid_paths: [
    "grid_paths<T>(grid)",
    "右移或下移。# 是障碍，返回从左上角到右下角的路径数。",
  ],
  dag_fold: [
    "dag_fold(g, relax)",
    "零基邻接表，按拓扑序执行 relax(u,v)，返回拓扑序。有环返回 nullopt 且不执行任何回调。",
  ],
  interval_merge: [
    "interval_merge<T>(n, merge[, &split])",
    "merge(l,k,r) 返回合并半开区间 [l,k) 与 [k,r) 的额外代价。可输出最左切点表。",
  ],
  value_knapsack: [
    "value_knapsack(capacity, items)",
    "非负重量和非负整数价值。每件最多用一次，返回可达的最大总价值。",
  ],
  digit_dp: [
    "digit_dp<T, WithSum>(lo, hi, states, start, step)",
    "十进制闭区间。step(s,d) 返回新状态或 −1 拒绝。忽略前导零，整数零单独读一个 0。按终态返回 count 和可选的 sum。",
  ],
  extremum_partition: [
    "extremum_partition<T>(keys,reward[,extreme,better])",
    "每段取极值下标的收益。默认使用最右侧最小值，求最大总收益。两个比较器均为严格比较。返回所有前缀的答案。",
  ],
  domino: [
    "domino_tilings<T>(grid)",
    "带障碍棋盘，多米诺完整覆盖方案数。# 表示障碍，自动沿较短边扫描，短边小于 31，实际通常不超过 15。",
  ],
  dependency_knapsack: [
    "dependency_knapsack(W,parent,weight,value)",
    "编号不要求拓扑序，根用 −1，可传入多棵树。返回各容量上限的最优值。时间与空间均为 O(nW)。",
  ],
  stacking: [
    "best_stack<T>(blocks)",
    "每块用 (自重,上方可承重,价值) 表示，可重排。返回最大总价值，空塔合法。",
  ],
  deque_game: [
    "deque_game(a)",
    "每轮从两端取一个，必须取完。返回先手得分减后手得分。",
  ],
  set_cover: [
    "set_cover<T>(n, items)",
    "每个选项为 (掩码,非负费用)。返回最少费用和选项原下标，不能覆盖返回 nullopt。",
  ],
  permanent: [
    "permanent<T>(matrix) / permanent_ryser<T>(matrix)",
    "方阵的积和式，列排列逐项相乘再求和。0/1 方阵对应完美匹配计数。Ryser 用 O(n) 额外空间，注意中间乘积溢出。",
  ],
  open_groups: [
    "group_ranges<T>(values,K)",
    "统计有身份元素的无序分组。返回极差和恰为 0 到 K 的方案数分布。",
  ],
  lcs_distribution: [
    "lcs_distribution<T>(pattern,alphabet,n)",
    "枚举字母表中所有长度为 n 的字符串，返回各 LCS 长度的计数。字母表不重复，模式长 m<31，空间 O(σ2ᵐ)。",
  ],
  plug_cycle: [
    "grid_cycles<T>(grid) / grid_hamilton_paths<T>(grid, start, goal)",
    "网格短边至多 14。统计覆盖所有 . 格的无向单回路或指定端点路径。坐标为原网格从 0 开始的 (行, 列)。",
  ],
  ordered_matching: [
    "ordered_matching<T>(n,m,cost[, &columns])",
    "将 n 行依次匹配到严格递增的 m 列子序列，返回最小费用。可分治还原列下标，要求代价可重复求值。n>m 时返回 nullopt。",
  ],
  palindrome_paths: [
    "palindrome_paths<T>(grid)",
    "每个格子是一个字符，向右或下走。建议先转置使行数不超过列数，时间 O(h²(h+w))。",
  ],
  digit_permutations: [
    "digit_permutations<T>(digits,mod)",
    "数字字符串非空，不允许前导零。每个不同排列只计一次，返回各余数的方案数。",
  ],
  keyboard_layout: [
    "keyboard_layout(text,m[,first])",
    "字符从 first 开始连续编号，默认从 a 开始。返回最小距离和及从左到右的字母编号。",
  ],
  diameter_cuts: [
    "diameter_cuts<T>(parent,k)",
    "根为 0，parent[0]=−1，其他父亲编号小于孩子。统计每个连通块直径至多 k 的删边方案。",
  ],
  and_segments: [
    "and_segments<T>(n,B,rules)",
    "每条约束为 (l,r,x)，要求半开区间 [l,r) 的按位与为 x。B 不超过 32。",
  ],
  lcis: [
    "lcis(a,b)",
    "返回一组最长公共严格上升子序列的两列原下标。不可变前驱结点最坏占用 O(nm) 空间。",
  ],
  hu_tucker: [
    "hu_tucker(weights)",
    "非负权重，保持叶子顺序，返回最小合并代价。时间 O(n log n)，空间 O(n)，不输出合并树。",
  ],
  knapsack2d: [
    "Knapsack2D<T>(W,H)",
    "二维容量上限，支持 once(w,h,v) 和 unlimited(w,h,v)。单个费用可为零，完全背包不允许两项都是零。",
  ],
  tropical_power: [
    "tropical_power(matrix,k,inf[,better])",
    "恰走 k 步的全点对最优费用。最大化时传入负无穷和 std::greater<>{}。所有有限路径和须可表示且不同于哨兵。",
  ],
  rollback_knapsack: [
    "RollbackKnapsack<T>(W[, neg_inf])",
    "snapshot() 创建检查点。rollback(s) 恢复并消费该检查点及其后所有检查点。支持 once、bounded、unlimited、group 与只读下标。",
  ],
  knapsack: [
    "Knapsack<T>(W[, neg_inf])",
    "至多或恰好容量，支持 once、unlimited、bounded、group 和 reachable。",
  ],
  lis: [
    "lis_indices(a, strict=true) / lis_indices_by(n, key, strict=true)",
    "返回原下标。非降序列传 false，key(i) 可按需取值。",
  ],
  strict_chain_2d: [
    "strict_chain_2d(points, x, y)",
    "C++23。输入支持随机访问和取长度。x、y 接受成员指针或投影函数。返回相对于输入范围的下标。",
  ],
  partition: [
    "partition_min(cost[, &blocks]) / partition_max(cost[, &blocks])",
    "返回所有子集的最优值。blocks 可选输出全集的最优划分，每个非空掩码代表一组。",
  ],
  monotone_minima: [
    "monotone_minima(n, m, cost)",
    "cost(row,col) 的最左最优列不降。自定义比较用 monotone_argmin(n,m,better)。",
  ],
  smawk: [
    "smawk(n, m, cost)",
    "全单调矩阵返回最左最优列。smawk_argmin 接受 better(row,x,y)，x>y，严格更优才返回 true。",
  ],
  online_monge: [
    "monge_dp<T>(n, cost)",
    "cost(j,i) 按前驱、终点传参，返回含空前缀的最小费用表。",
  ],
  larsch: [
    "larsch_dp<T>(n, cost, &parent)",
    "省略第三参可只求费用。定制转移用 larsch(n,value,commit)，value(j,i) 求候选，commit(i,j) 按终点递增写入状态。",
  ],
  knuth: [
    "Knuth<T>(n, cost)",
    "cost(l,r) 为闭区间代价。字段 dp 和 opt 分别保存费用与切点。",
  ],
  aliens: [
    "aliens_search(k, lo, hi, solve)",
    "solve(p) 返回 {含罚金的最小值, 最少次数}。结果为 {原值, 支持罚金}。只要原值用 aliens。",
  ],
  minplus: [
    "minplus(a,b[, &arg]) / maxplus(a,b[, &arg])",
    "首列任意，第二列分别要求凸或凹。arg[k] 保存第一列最左最优下标。",
  ],
  convex_convolution: [
    "convex_minplus(a,b[, &arg])",
    "两列均凸才用差分归并，arg[k] 保存最左最优切点，与 minplus 一致。",
  ],
  threshold_allocation: [
    "allocate_threshold(cap,k,delta) / allocate_at_least(cap,target,gain)",
    "固定次数传非降边际成本 delta(i,t)。固定收益目标传累计收益 gain(i,t)，要求边际非负且非增，返回可选的最少投入方案。",
  ],
  allocation: [
    "allocate_convex<T>(cap,k,delta)",
    "delta(i,t) 从 t=1 开始，返回 {总增量成本, 分配向量}。",
  ],
  unimodal: [
    "argmin_unimodal(l,r,f)",
    "整数闭区间，返回最左最小点。只允许谷底出现平台。",
  ],
  squared_distance: [
    "squared_distance(f)",
    "输入有限 long long 数组，输出所有位置的平方距离变换。",
  ],
  isotonic: [
    "isotonic_l2(a[, weight])",
    "返回最小二乘非降拟合序列。可传正权重，计算类型 long double。",
  ],
  isotonic_l1: [
    "isotonic_l1(a[, weights]) / isotonic_asymmetric(a, below, above)",
    "返回使总费用最小的非降序列。可为每个点给出不同的调低、调高单位费用，权重使用正整数。",
  ],
  weighted_intervals: [
    "weighted_intervals(jobs)",
    "Job<X,T> 使用半开区间，返回 {最大收益, 按时间排列的原下标}。",
  ],
  monge_partition: [
    "monge_partition<T>(n,k,cost[, &cuts])",
    "返回最优值。可选输出 k+1 个边界，cost(j,i) 计算 [j,i)。",
  ],
  monge_k_edges: [
    "monge_k_edges(n,k,cost,lo,hi[, &cuts])",
    "返回恰好 k 段的最优值，可还原 k+1 个端点。整数边权，lo 和 hi 是罚金边界。",
  ],
  monge_check: [
    "monge_violation(n,cost)",
    "返回首个违规的相邻矩形左上角 (j,i)，没有反例时返回 nullopt。",
  ],
  weight_knapsack: [
    "weight_knapsack<T>(W,items)",
    "items 为 (正重量,价值) 数对。每件最多一次，返回所有容量上限的最优值。",
  ],
  segment_gains: [
    "segment_gains(a)",
    "用有符号类型，返回至多选 0 到 n 段的各个最大和。",
  ],
};
const presets = [
  ["稀疏与折半背包", ["sparse_knapsack", "mitm_knapsack", "value_knapsack"]],
  ["恰好 k 段", ["monge_check", "monge_partition", "monge_k_edges"]],
  ["凸卷积背包", ["minplus", "weight_knapsack", "knapsack"]],
  ["保序拟合", ["isotonic", "isotonic_l1"]],
  ["预算分配", ["allocation", "threshold_allocation"]],
  ["多维与依赖背包", ["knapsack2d", "dependency_knapsack", "value_knapsack"]],
  ["轮廓与插头", ["domino", "plug_cycle"]],
  ["区间合并", ["interval_merge", "knuth", "hu_tucker"]],
  ["数位与重排", ["digit_dp", "digit_permutations"]],
];
function mountBuilder(el, entries) {
  const { recipes, sharedNames, standardFor } = shared;
  function standardBadge(names, example) {
    const version = standardFor(names, example);
    return version === 17 ? "" : ` <small>C++${version}</small>`;
  }
  const title = (name) => name.split("/").pop();
  const pick = (name, label) =>
    `<label title="${name}"><input type="checkbox" value="${name}">${label}${standardBadge([name])}</label>`;
  const groups = ["ds", "graph", "comb", "string", "game"]
    .map((repo) => {
      const list = sharedNames.filter((n) => n.startsWith(repo + "/"));
      return `<details class="foreign"><summary>cp_${repo} · ${list.length}</summary><div class="picks">${list.map((n) => pick(n, title(n))).join("")}</div></details>`;
    })
    .join("");
  el.innerHTML = `<details class="panel builder"><summary>组合模板 · ${entries.length} 份本地 + ${sharedNames.length} 份跨库</summary>
 <div class="builder-grid">
 <section class="bundle-choices">
 <input type="search" id="pick-filter" aria-label="筛选组合器组件" placeholder="在示例和组件中筛选题号、算法、文件名…">
 <p class="muted" id="pick-total" role="status"></p>
 <h3 id="recipe-heading">可运行示例</h3><div class="flex recipe-buttons">${Object.entries(
   recipes,
 )
   .map(
     ([id, r]) =>
       '<button data-recipe="' +
       id +
       '">' +
       r.title +
       standardBadge(r.names, r) +
       "</button>",
   )
   .join("")}</div>

 <div class="flex"><strong>本地预设</strong>${presets.map(([title], i) => '<button data-preset="' + i + '">' + title + "</button>").join("")}<button data-preset="-1">清空</button></div>
 <div class="picks local-picks">${entries
   .slice()
   .sort((a, b) => a.src.localeCompare(b.src))
   .map((e) => pick(e.src, e.src))
   .join("")}</div>
 <h3 id="foreign-heading">跨库模块</h3><p class="muted">按需从 GitHub Raw 加载固定版本，保留原命名空间、注释和许可。合并结果标明所需的最高编译标准。</p>
 <div class="foreign-list">${groups}</div>
 </section>
 <section class="bundle-preview">
 <section id="recipeNote" hidden></section>
 <div id="selected" class="flex"></div>
 <div class="flex"><label><input id="compact" type="checkbox" checked> 精简本地注释</label><button class="primary" id="bundleCopy" disabled>复制组合代码</button><button id="bundleFile" disabled>下载 .hpp</button><button id="retry" hidden>重试</button></div>
 <p id="summary" class="muted" aria-live="polite"></p><pre hidden id="combined" tabindex="0" aria-label="组合源码"></pre></section></div></details>`;
  const $ = (selector) => el.querySelector(selector),
    inputs = [...el.querySelectorAll(".picks input")];
  const copy = $("#bundleCopy"),
    download = $("#bundleFile"),
    pre = $("#combined"),
    info = $("#summary"),
    retry = $("#retry"),
    note = $("#recipeNote");
  const filter = $("#pick-filter"),
    exampleButtons = [...el.querySelectorAll("[data-recipe]")];
  const searchable = inputs.map((input) => {
    const name = input.value;
    return normalizeSearch(
      [
        name,
        entries.find((e) => e.src === name)?.name,
        ...(api[name] || []),
      ].join(" "),
    );
  });
  const external = [...el.querySelectorAll(".foreign")];
  let savedOpen = null;
  filter.oninput = () => {
    const q = normalizeSearch(filter.value);
    const found = new Set();
    let examples = 0;
    for (const button of exampleButtons) {
      const id = button.dataset.recipe,
        r = recipes[id];
      button.hidden = !normalizeSearch(
        [id, r.task, r.title, ...r.names].join(" "),
      ).includes(q);
      if (!button.hidden) {
        ++examples;
        for (const n of r.names) found.add(n);
      }
    }
    $("#recipe-heading").hidden = !examples;
    let hits = 0;
    inputs.forEach((input, i) => {
      input.parentElement.hidden = !(
        searchable[i].includes(q) || found.has(input.value)
      );
      if (!input.parentElement.hidden) ++hits;
    });
    if (q && !savedOpen) savedOpen = external.map((d) => d.open);
    external.forEach((d, i) => {
      d.hidden = !d.querySelector("label:not([hidden])");
      if (q) d.open = !d.hidden;
      else if (savedOpen) d.open = savedOpen[i];
    });
    if (!q) savedOpen = null;
    const hide = external.every((d) => d.hidden);
    $("#foreign-heading").hidden = hide;
    $("#foreign-heading").nextElementSibling.hidden = hide;
    $("#pick-total").textContent = q
      ? "匹配 " + examples + " 个示例 · " + hits + " 个组件（含示例依赖）"
      : "";
  };
  let version = 0,
    example = null;
  async function update() {
    const id = ++version;
    const picked =
      example?.names ?? inputs.filter((i) => i.checked).map((i) => i.value);
    pre.hidden = copy.disabled = download.disabled = retry.hidden = true;
    copy.textContent = example ? "复制完整程序" : "复制组合代码";
    download.textContent = example ? "下载 .cpp" : "下载 .hpp";
    note.hidden = !example;
    $(".builder").classList.toggle("has-recipe", !!example);
    for (const button of el.querySelectorAll("[data-recipe]"))
      button.setAttribute(
        "aria-pressed",
        String(recipes[button.dataset.recipe] === example),
      );
    if (example) {
      note.innerHTML =
        '<b></b><p></p><details><summary>查看主函数</summary><pre></pre></details><div class="io">' +
        (example.input
          ? '<div>样例输入<pre class="sample-input"></pre></div>'
          : "") +
        '<div>预期输出<pre class="sample-output"></pre></div></div>';
      note.querySelector("b").textContent = example.title;
      note.querySelector("p").textContent = example.note;
      note.querySelector("details pre").textContent = example.main;
      note.querySelector(".sample-output").textContent = example.out;
      if (example.input)
        note.querySelector(".sample-input").textContent = example.input;
    }
    $("#selected").innerHTML = picked
      .map((n) => '<button data-remove="' + n + '">' + n + " ×</button>")
      .join("");
    info.textContent = picked.length
      ? "正在合并…"
      : "选择示例、预设或勾选头文件。";
    if (!picked.length) return;
    try {
      const result = await shared.build(
        picked,
        $("#compact").checked,
        async (name) => {
          const res = await fetch("snippets/" + name + ".hpp");
          if (!res.ok) throw Error(name + " 加载失败");
          return res.text();
        },
        shared.online,
        combineHeaders,
        example,
      );
      if (id !== version) return;
      const extra = result.names.filter((n) => !picked.includes(n));
      const code =
        "// C++" +
        result.standard +
        "\n" +
        result.code +
        (example ? "\n" + example.main + "\n" : "");
      info.textContent =
        "C++" +
        result.standard +
        " · 已选 " +
        picked.length +
        " 份 · 合并后 " +
        (code.split("\n").length - 1) +
        " 行" +
        (extra.length ? " · 自动加入 " + extra.join("、") : "");
      pre.textContent = code;
      pre.hidden = copy.disabled = download.disabled = false;
      pre.scrollTop = pre.scrollLeft = 0;
    } catch (err) {
      if (id === version) {
        info.textContent = err.message;
        retry.hidden = false;
      }
    }
  }
  function choose(names, recipe = null) {
    example = recipe;
    inputs.forEach((i) => (i.checked = names.includes(i.value)));
    update();
  }
  function custom() {
    example = null;
    if (location.hash.startsWith("#code?"))
      history.replaceState(null, "", "#code");
  }
  el.onchange = (e) => {
    if (e.target === filter) return;
    if (e.target.id !== "compact") custom();
    update();
  };
  el.onclick = (e) => {
    const btn = e.target.closest("button");
    if (!btn) return;
    const { recipe, preset, remove } = btn.dataset;
    if (recipe) {
      const hash = "#code?recipe=" + recipe;
      if (location.hash === hash)
        choose(recipes[recipe].names, recipes[recipe]);
      else location.hash = hash;
    }
    if (preset !== undefined) {
      custom();
      choose(presets[+preset]?.[1] || []);
    }
    if (remove) {
      custom();
      inputs.find((i) => i.value === remove).checked = false;
      update();
    }
  };
  retry.onclick = update;
  copy.onclick = () => copySource(copy, pre);
  download.onclick = () => {
    const a = document.createElement("a");
    a.href = URL.createObjectURL(
      new Blob([(example ? "" : "#pragma once\n") + pre.textContent], {
        type: "text/plain",
      }),
    );
    a.download = example?.task
      ? (example.task.length === 1 ? "dp" : "") +
        example.task.toLowerCase().replace(":", "") +
        ".cpp"
      : example
        ? "example.cpp"
        : "cp_dp.hpp";
    a.click();
    setTimeout(() => URL.revokeObjectURL(a.href), 1000);
  };
  el.openSelection = (params) => {
    const key = params.get("recipe"),
      name = params.get("module");
    if (Object.hasOwn(recipes, key)) choose(recipes[key].names, recipes[key]);
    else if (sharedNames.includes(name)) choose([name]);
    else return;
    $(".builder").open = true;
    const wide = matchMedia("(min-width: 1550px)").matches;
    $(wide ? ".builder" : ".bundle-preview").scrollIntoView({ block: "start" });
  };
  update();
}
async function copySource(button, pre) {
  try {
    await navigator.clipboard.writeText(pre.textContent);
    button.textContent = "已复制";
  } catch {
    getSelection().selectAllChildren(pre);
    button.textContent = "已选中，请手动复制";
  }
}

if (typeof module !== "undefined")
  module.exports = { combineHeaders, api, presets };
