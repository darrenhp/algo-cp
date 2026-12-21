function bundle(items) {
  return [...new Set(items.flatMap((x) => x.parts))]
    .map((i) => chunks[i])
    .join("");
}
for (const x of catalog) x.code = bundle([x]);

const $ = (s) => document.querySelector(s);
const icons = {
  search: '<circle cx="10.5" cy="10.5" r="7.5"/><path d="m16 16 5 5"/>',
  moon: '<path d="M21 13A9 9 0 0 1 11 3a9 9 0 1 0 10 10Z"/>',
  sun: '<circle cx="12" cy="12" r="4"/><path d="M12 2v2m0 16v2M2 12h2m16 0h2M5 5l1 1m12 12 1 1M5 19l1-1M18 6l1-1"/>',
  book: '<path d="M12 6Q7 3 2 5v14q5-2 10 1 5-3 10-1V5q-5-2-10 1v14"/>',
  code: '<path d="m7 7-5 5 5 5M17 7l5 5-5 5M14 4l-4 16"/>',
  all: '<rect x="3" y="3" width="7" height="7" rx="1.5"/><rect x="14" y="3" width="7" height="7" rx="1.5"/><rect x="3" y="14" width="7" height="7" rx="1.5"/><rect x="14" y="14" width="7" height="7" rx="1.5"/>',
  core: '<path d="m12 3 10 5-10 5L2 8zM2 12l10 5 10-5M2 16l10 5 10-5"/>',
  tree: '<path d="M12 7v5H5v4m7-4h7v4"/><rect x="9" y="2" width="6" height="5" rx="1"/><rect x="2" y="16" width="6" height="5" rx="1"/><rect x="16" y="16" width="6" height="5" rx="1"/>',
  paths:
    '<circle cx="5" cy="18" r="2.5"/><circle cx="19" cy="5" r="2.5"/><path d="M7 18h10a3 3 0 0 0 0-6H7a3.5 3.5 0 0 1 0-7h9"/>',
  structure:
    '<circle cx="12" cy="5" r="3"/><circle cx="5" cy="18" r="3"/><circle cx="19" cy="18" r="3"/><path d="M8 18h8M10 8l-4 7M14 8l4 7"/>',
  flow: '<path d="M2 6h17l-3-3m3 3-3 3M22 17H5l3-3m-3 3 3 3"/>',
  matching:
    '<circle cx="5" cy="5" r="2.5"/><circle cx="5" cy="19" r="2.5"/><circle cx="19" cy="5" r="2.5"/><circle cx="19" cy="19" r="2.5"/><path d="m7 7 10 10M7 17 17 7"/>',
  dynamic: '<path d="M13 2 3 14h8l-1 8 11-13h-9Z"/>',
  optimization: '<path d="M4 20h16M5 16l5-6 4 3 6-9m-6 0h6v6"/>',
  copy: '<rect x="8" y="8" width="13" height="13" rx="2"/><path d="M15 5a2 2 0 0 0-2-2H5q-2 0-2 2v8a2 2 0 0 0 2 2"/>',
  save: '<path d="M6 3h12q1 0 1 1v17l-7-4.5L5 21V4q0-1 1-1Z"/>',
  close: '<path d="m5 5 14 14M19 5 5 19"/>',
  check: '<path d="m4 12 5 5L20 6"/>',
};
function icon(key, size = 18, filled = false) {
  return `<svg width="${size}" height="${size}" viewBox="0 0 24 24" stroke="currentColor" fill="${filled ? "currentColor" : "none"}" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">${icons[key]}</svg>`;
}
const groups = {
  all: "全部专题",
  range: "区间与前缀",
  segment: "线段树",
  jump: "倍增与状态转移",
  bits: "线性基与位运算",
  order: "有序集合与序列",
  version: "版本与并查集",
  offline: "离线与分块",
  plane: "二维查询与扫描线",
  convex: "直线与凸函数",
};
const bands = [
  "全部分段",
  "≤ 1400",
  "1401 – 1799",
  "1800 – 2199",
  "2200 – 2499",
  "2500 – 2799",
  "2800 +",
];
const band = ({ rating: r }) =>
  r <= 1400 ? 1 : r < 1800 ? 2 : r < 2200 ? 3 : r < 2500 ? 4 : r < 2800 ? 5 : 6;
const badge = (x) =>
  `<span class="badge" title="建议学习分数">CF ${x.rating}</span>`;
const esc = (s) =>
  s.replaceAll("&", "&amp;").replaceAll("<", "&lt;").replaceAll(">", "&gt;");
const read = (k, fallback) => {
  try {
    return JSON.parse(localStorage.getItem("cpds." + k)) ?? fallback;
  } catch {
    return fallback;
  }
};
function write(k, v) {
  try {
    localStorage.setItem("cpds." + k, JSON.stringify(v));
  } catch {
    notify("当前浏览器无法保存偏好");
  }
}
// Keep existing bookmarks, selection and progress after consolidating headers.
const moved = new Map([
  ["window_min", "monotone_queue"],
  ["doubling", "binary_lifting"],
  ["fenwick_monoid", "fenwick"],
  ["persistent_sequence", "treap"],
  ["persistent_dynamic_segtree", "persistent_lazy_segtree"],
  ["solution/doubling", "solution/binary_lifting_abc241e"],
  ["solution/doubling_cf702e", "solution/binary_lifting_cf702e"],
]);
const resolveId = (id) => moved.get(id) ?? id;
function readIds(key) {
  const ids = read(key, []);
  return Array.isArray(ids) ? ids.map(resolveId) : [];
}
const saved = new Set(readIds("saved")),
  done = new Set(readIds("done"));
let group = "all",
  level = 0,
  tab = "library",
  timer;
const input = $("#search input"),
  dialog = $("dialog");
function notify(text) {
  const box = $("#toast");
  (dialog.open ? dialog : document.body).append(box);
  box.textContent = text;
  box.style.display = "block";
  clearTimeout(timer);
  timer = setTimeout(() => (box.style.display = "none"), 1900);
}
function theme(dark) {
  document.documentElement.classList.toggle("dark", dark);
  $("#theme").innerHTML = icon(dark ? "sun" : "moon", 19);
}
theme(read("dark", false));
$("#theme").onclick = () => {
  const dark = !document.documentElement.classList.contains("dark");
  theme(dark);
  write("dark", dark);
};
$("#setup").innerHTML = icon("book", 20);
$("#setup").onclick = () => (location.hash = "guide");
$("#search").insertAdjacentHTML("afterbegin", icon("search", 17));
if (!navigator.platform.includes("Mac")) $("kbd").textContent = "Ctrl K";
$(".facts").innerHTML =
  `<span>${icon("code", 17)} ${catalog.length} 个模板</span><span>${icon("all", 15)} ${Object.keys(groups).length - 1} 个专题</span><span>${icon("core", 16)} GNU C++23</span>`;

// Clicking a leaf updates just its ancestors.
const values = [3, 1, 4, 1, 5, 9, 2, 6];
function drawTree(active = 5) {
  const sums = Array(8).fill(0).concat(values);
  for (let i = 7; i; i--) sums[i] = sums[2 * i] + sums[2 * i + 1];
  const point = (i) => {
    const d = Math.floor(Math.log2(i)),
      width = 2 ** d;
    return [235 + ((i - 1.5 * width + 0.5) * 440) / width, 22 + d * 41];
  };
  let edges = "",
    nodes = "";
  for (let i = 1; i <= 15; i++) {
    const [x, y] = point(i),
      [px, py] = point(i >> 1 || 1);
    const leaf = i >= 8,
      on = (8 + active) >> (3 - Math.floor(Math.log2(i))) === i;
    if (i > 1)
      edges +=
        '<line x1="' +
        x +
        '" y1="' +
        y +
        '" x2="' +
        px +
        '" y2="' +
        py +
        '" stroke="' +
        (on ? "var(--accent)" : "var(--link)") +
        '" stroke-width="' +
        (on ? 2.6 : 1.4) +
        '"/>';
    nodes += `<g transform="translate(${x},${y})" ${leaf ? `role="button" tabindex="0" aria-label="修改位置 ${i - 8} 的值 ${sums[i]}" data-leaf="${i - 8}"` : ""}>
      <rect x="-18" y="-13" width="36" height="26" rx="7" fill="${on ? "var(--accent)" : "var(--card)"}" stroke="${on ? "var(--accent)" : "var(--link)"}"/>
      <text y="5" fill="${on ? "var(--card)" : "var(--text)"}">${sums[i]}</text></g>`;
  }
  $("#network").innerHTML =
    `<g text-anchor="middle" style="font:600 14px var(--mono)">${edges}${nodes}</g><text x="235" y="182" text-anchor="middle" font-size="12" fill="var(--muted)">点击叶子 +1 · 观察区间和</text>`;
}
drawTree();
function changeLeaf(e) {
  const leaf = e.target.closest("[data-leaf]");
  if (!leaf) return;
  const i = Number(leaf.dataset.leaf);
  values[i] = (values[i] + 1) % 100;
  drawTree(i);
  if (e.type === "keydown") $(`[data-leaf="${i}"]`).focus();
}
$("#network").onclick = changeLeaf;
$("#network").onkeydown = (e) => {
  if (["Enter", " "].includes(e.key)) {
    e.preventDefault();
    changeLeaf(e);
  }
};
const choices = [
  [
    "区间排序与动态 DP",
    "键决定次序，值决定贡献。按键排序维护正反两个方向，固定顺序的 DP 则按中间状态合并转移矩阵。",
    "sortable_segtree",
    "monoid",
    "tropical_matrix",
  ],
  [
    "坐标很大，修改整段或整块",
    "一维在线修改可以动态开点。二维矩形批量修改后求和，用扫描线累计差分。",
    "dynamic_lazy_segtree",
    "rectangle_add_sum",
    "rectangle_union",
  ],
  [
    "相同合并规则，切换容器",
    "按下标依次复合函数可用同一份幺半群。静态查询、单点修改、滑窗和区间覆盖各有对应容器。",
    "monoid",
    "segtree",
    "swag",
    "range_assign_prod",
  ],
  [
    "批量合并与历史修改",
    "两段逐项连边用区间并行并查集。区间更新需要沿分支撤销时，可复用普通懒线段树的作用规则。",
    "range_parallel_unionfind",
    "actions",
    "rollback_lazy_segtree",
  ],
  [
    "回看历史连通性",
    "只在末尾加边时记录挂接时刻。从旧图继续加边时保留分支。若只求最早达标的前缀，可把询问一起二分。",
    "partial_unionfind",
    "persistent_unionfind",
    "parallel_first_true",
  ],
  [
    "操作会失效或删除",
    "每个事件有生存期时，按时间分治。叶子需要判定异色约束或求最大异或时，配合相应的回滚结构。",
    "time_segment_tree",
    "rollback_parity",
    "rollback_weighted_dsu",
    "rollback_xor_basis",
  ],
  [
    "从旧版本继续修改",
    "数组单点修改复制一条路径。跨版本复制区间要处理两边的标记。若还需动态增删键，按排名查询，使用可持久化 Treap。",
    "persistent_segtree",
    "persistent_lazy_segtree",
    "persistent_affine",
    "persistent_treap",
    "weight_balanced_tree",
    "treap",
  ],
  [
    "更新很难直接合并",
    "取模可用 max_right 跳过小值。区间加与 GCD 可用差分。翻转时同时维护两种字符的连续段，截断时追踪最大值组。",
    "range_mod",
    "range_add_gcd",
    "binary_runs",
    "history_beats",
  ],
  [
    "重复执行同一转移",
    "同一张后继表可查落点、入环点和环长。需要累计路径贡献时传入幺半群。",
    "binary_lifting",
  ],
  [
    "一段中选若干数异或",
    "区间限定选带位置的基，按栈序撤销选可回滚的基。只选一个数则用字典树。",
    "xor_basis",
    "range_xor_basis",
    "rollback_xor_basis",
    "binary_trie",
  ],
  [
    "区间变换与历史版本",
    "只看单点可用对偶线段树。要维护聚合值就定义标记映射，历史分支使用路径复制。",
    "dual_segtree",
    "lazy_segtree",
    "persistent_lazy_segtree",
  ],
  [
    "不同值与缺失值",
    "按右端点离线，用最后出现位置统计不同值或最小缺失值。整段插入删除可用区间集合。",
    "range_distinct",
    "range_mex",
    "interval_set",
  ],
  [
    "有序多重集还是动态序列",
    "按键排名时维护有序多重集。按下标切分、翻转和仿射修改时使用隐式平衡树。",
    "ordered_treap",
    "lazy_treap",
  ],
  [
    "直线与线段最值",
    "斜率递减时维护单调凸包。任意顺序插入时可用动态凸包，限制横坐标时选李超树，按时间删除可配合回滚。",
    "monotone_cht",
    "line_container",
    "li_chao",
    "rollback_li_chao",
  ],
  [
    "静态区间聚合",
    "幂等运算可以用 ST 表。一般结合运算用猫树，或用 Sqrt Tree 降低预处理空间的渐进上界。",
    "sparse_table",
    "disjoint_sparse_table",
    "sqrt_tree",
  ],
  [
    "静态区间的频次与权值和",
    "归并树在每个覆盖节点二分。分数级联把根上的二分结果逐层传递，查询少一个对数因子。",
    "merge_sort_tree",
    "fractional_cascading",
  ],
  [
    "区间第 k 小",
    "静态在线用小波矩阵，需要前缀版本用主席树。可离线时还可同时二分所有答案。固定长度带修可离线整体二分。需要在线插入删除可用动态小波矩阵。",
    "wavelet_matrix",
    "chairman",
    "parallel_bs",
    "dynamic_kth",
    "dynamic_wavelet_matrix",
  ],
  [
    "区间批量修改",
    "加法可差分，覆盖和乘法用仿射标记。取最小再求和需要记录次大值。",
    "range_bit",
    "affine_sum",
    "beats",
    "history_max",
  ],
  [
    "异或置换与区间反转",
    "整组按下标位交换，用异或掩码。任意子段反转用隐式 Treap。需要保留历史分支时，复制可持久化序列。",
    "xor_segtree",
    "lazy_treap",
    "treap",
  ],
  [
    "区间统计难合并",
    "静态众数可预处理完整块。窗口单向滑动可双栈聚合。任意区间能增删就考虑莫队，有修改再引入时间维。",
    "swag",
    "range_mode",
    "mo",
    "mo_updates",
    "rollback_mo",
  ],
  [
    "二维点与矩形",
    "稠密网格用二维树状数组，更新位置已知可用树套树，未知时可动态开点。求面积并要维护覆盖长度。",
    "bit2d",
    "range_tree",
    "rectangle_moment",
    "dynamic_segtree_2d",
    "rectangle_union",
  ],
  [
    "动态序列与集合",
    "位置会改变时按排名切分序列。小整数前驱可逐层跳位图，异或最值按位贪心。",
    "treap",
    "top_k",
    "fast_set",
    "binary_trie",
  ],
  [
    "DP 转移优化",
    "候选写成直线取下包络用李超树。代价是凸分段线性函数时尝试维护折点。若查询时间递增且按下标换线，考虑 KTT。",
    "li_chao",
    "slope_trick",
    "kinetic",
  ],
];
$("#choices").innerHTML =
  choices
    .map(
      ([title, note, ...ids]) =>
        `<section><b>${title}</b><p>${note}</p>${ids.map((id) => `<a href="#${id}">${catalog.find((x) => x.id === id).title} ↗</a>`).join(" ")}</section>`,
    )
    .join("") +
  '<section><b>树上路径、动态森林与连通性</b><p>树上及图论专题继续使用 CP Graph。</p><a href="https://darrenhp.github.io/cp_graph/#hld">树链剖分 ↗</a> <a href="https://darrenhp.github.io/cp_graph/#link_cut">LCT ↗</a> <a href="https://darrenhp.github.io/cp_graph/#offline_connectivity">动态连通性 ↗</a></section>';

const solutionsByHash = new Map();
for (const x of catalog) {
  x.solutions?.forEach((sol, i) =>
    solutionsByHash.set("solution/" + sol.id, { x, sol, i }),
  );
}
$("#solutions summary").textContent = "实战题解 · " + solutionsByHash.size;
$("#solution-list").innerHTML = [...solutionsByHash]
  .map(
    ([key, { x, sol }]) =>
      `<a href="#${key}">${sol.title}<small>${x.title}</small></a>`,
  )
  .join("");
function favorite(x) {
  const yes = saved.has(x.id);
  return `<button class="fav ${yes ? "selected" : ""}" data-save="${x.id}" title="${yes ? "取消收藏" : "收藏"}" aria-pressed="${yes}">${icon("save", 18, yes)}</button>`;
}
const stages = [
  ["≤ 1400 · 基础", "处理重复合并、空集合和下标转换。"],
  [
    "1401 – 1799 · 区间基本功",
    "比较静态和动态操作，写出每种结构需要的运算性质。",
  ],
  [
    "1800 – 2199 · 补齐常用模型",
    "从 2100 起步可先限时做一遍树上二分、主席树和普通莫队，再对照暴力检查边界。",
  ],
  [
    "2200 – 2499 · 拆解操作",
    "同一道第 k 小分别用整体二分和小波矩阵。复盘能否离线、需要多少内存、哪个维度有序。",
  ],
  [
    "2500 – 2799 · 证明复杂度",
    "用重复极值构造反例，解释 Beats 为什么有时必须下传。用小规模枚举验证凸 DP。",
  ],
  [
    "2800 → 3000+ · 综合训练",
    "给已做题加入强制在线或更紧的内存限制。记录原解在哪一步失效，再比较位图、持久化与分块方案。",
  ],
];
function outline() {
  const [intro, ...parts] = roadmap.split("\n## ");
  return `<details class="stage syllabus"><summary>完整分段清单 · 基础至 3000+</summary><p>${esc(intro.split("\n")[2])}</p>${parts
    .map((part) => {
      const [title, ...rows] = part.trim().split("\n");
      return `<details><summary>${esc(title)}</summary><ul>${rows
        .filter(Boolean)
        .map((row) => "<li>" + esc(row.slice(2)) + "</li>")
        .join("")}</ul></details>`;
    })
    .join("")}</details>`;
}
const solved = new Set(read("solved", []));
function exercises(x, boxes = false) {
  const sites = {
    cf: ["CF", "https://codeforces.com/problemset/problem/"],
    luogu: ["洛谷", "https://www.luogu.com.cn/problem/"],
    at: ["AtCoder", "https://atcoder.jp/contests/"],
    yuki: ["yukicoder", "https://yukicoder.me/problems/no/"],
    aoj: ["AOJ", "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id="],
    cses: ["CSES", "https://cses.fi/problemset/task/"],
    lc: ["Library Checker", "https://judge.yosupo.jp/problem/"],
  };
  return x.problem
    .split(",")
    .filter(Boolean)
    .map((id) => {
      const [site, ...parts] = id.includes("/") ? id.split("/") : ["lc", id];
      const [title, base] = sites[site];
      const suffix = parts.join(site === "at" ? "/tasks/" : "/");
      const label = site === "cf" ? parts.join("") : parts.at(-1);
      return `<span>${boxes ? '<input type="checkbox" aria-label="完成 ' + label + '" data-solved="' + id + '" ' + (solved.has(id) ? "checked" : "") + ">" : ""}<a href="${base + suffix}" target="_blank" rel="noopener">${title} ${label} ↗</a></span>`;
    })
    .join("");
}
let pendingOnly = false;
function road(xs) {
  return [3, 4, 5, 6, 1, 2]
    .map((i) => {
      const a = xs.filter((x) => band(x) === i);
      const remaining = a.filter((x) => !done.has(x.id));
      if (pendingOnly && !remaining.length) return "";
      return !a.length
        ? ""
        : `<section class="stage"><h3>${stages[i - 1][0]} · ${a.filter((x) => done.has(x.id)).length}/${a.length}</h3><p>${stages[i - 1][1]}</p>${(pendingOnly ? remaining : a).map((x) => `<div class="row"><input type="checkbox" aria-label="掌握${x.title}" data-done="${x.id}" ${done.has(x.id) ? "checked" : ""}><div class="task"><a href="${urlFor(x)}">${x.title}</a><div class="exercises">${exercises(x, true)}</div></div>${badge(x)}${favorite(x)}</div>`).join("")}</section>`;
    })
    .join("");
}
function training(xs) {
  const count = xs.filter((x) => done.has(x.id)).length;
  const problems = [...new Set(xs.flatMap((x) => x.problem.split(",")))];
  return (
    `<section class="stage progress"><div><strong>已掌握 ${count} / ${xs.length} · 已练 ${problems.filter((id) => solved.has(id)).length} / ${problems.length} 题</strong><progress value="${count}" max="${xs.length}"></progress></div><button data-pending aria-pressed="${pendingOnly}">${pendingOnly ? "显示全部" : "只看未掌握"}</button></section>` +
    outline() +
    (road(xs) || '<div class="empty">当前筛选范围内的模板已全部掌握。</div>')
  );
}
const home = $("#browse"),
  reader = $("#reader");
const urlFor = (x) => "#" + x.id;
const fileName = (x) => x.id + ".hpp";
let current = null,
  backY = 0;
$("#rating").innerHTML = bands
  .map((name, i) => `<option value="${i}">${esc(name)}</option>`)
  .join("");
const wideScreen = matchMedia("(min-width: 1920px)");

const picked = new Set(
  readIds("picked").filter((id) => catalog.some((x) => x.id === id)),
);
let fileKind = "全部";
let shown = [],
  previewId = "",
  benchMode = "source",
  exportText = "";
const kindOf = (x) => x.kind ?? "主模板";
function fileList(all) {
  const kinds = ["全部", "主模板", "组合", "规则"];
  const filter = (kind) =>
    kind === "全部" ? all : all.filter((x) => kindOf(x) === kind);
  if (!filter(fileKind).length) fileKind = "全部";
  const xs = filter(fileKind);
  shown = xs;
  const buttons = kinds
    .map((kind) => {
      const n = filter(kind).length;
      return `<button data-kind="${kind}" aria-pressed="${fileKind === kind}" ${n ? "" : "disabled"}>${kind} ${n}</button>`;
    })
    .join("");
  return `<section class="files"><div class="row"><h2>模板库 <small>${xs.length}</small></h2><span>勾选文件合并导出</span></div>
  <div class="kinds" role="group" aria-label="文件类型">${buttons}</div>
  <div class="filelist panel">${xs
    .map(
      (x) => `<div class="file-row">
    <input type="checkbox" aria-label="合并 ${fileName(x)}" data-pick="${x.id}" ${picked.has(x.id) ? "checked" : ""}>
    <button data-inspect="${x.id}" aria-controls="bench"><strong>${x.title}</strong><code>${fileName(x)}</code></button>
    <button data-quick="${x.id}" title="复制 ${fileName(x)}">${icon("copy", 16)}复制</button></div>`,
    )
    .join("")}</div></section>`;
}
function preview() {
  const bench = $("#bench"),
    editing = tab === "templates";
  const show =
    editing ||
    (wideScreen.matches &&
      ["library", "saved"].includes(tab) &&
      shown.length > 0);
  if (!editing) delete bench.dataset.merge;
  bench.hidden = !show;
  $("#layout").classList.toggle("with-preview", show);
  if (!show) {
    bench.replaceChildren();
    return;
  }
  const x = shown.find((t) => t.id === previewId) ?? shown[0];
  previewId = x?.id ?? "";
  for (const b of document.querySelectorAll("#cards [data-inspect]")) {
    const active = b.dataset.inspect === previewId;
    b.setAttribute("aria-current", String(active));
    b.parentElement.classList.toggle("previewing", active);
  }
  if (!editing) {
    bench.innerHTML = `<div class="row"><span class="caption">${icon("code", 17)} 模板速览</span>${badge(x)}</div>
      <h2><a href="#${x.id}">${x.title} ↗</a></h2>
      <p>${esc(x.desc)}</p>
      <div class="meta"><code class="file">${fileName(x)}</code>${esc(x.cost)}</div>
      <pre tabindex="0">${highlight(x.example)}</pre>
      <div class="actions"><button class="primary" data-quick="${x.id}">${icon("copy", 16)}复制模板</button><button data-sample="${x.id}">复制可运行示例</button><a href="#${x.id}">查看讲解 →</a></div>
      <h3>使用边界</h3><p>${esc(x.note)}</p>
      <div class="exercises">${exercises(x)}</div>`;
    return;
  }
  const files = [...picked].map((id) => byId.get(id));
  if (!files.length && benchMode === "merge") benchMode = "source";
  const mode = !x && files.length ? "merge" : benchMode,
    merge = mode === "merge",
    sample = mode === "sample";
  // Filtering changes the file list, but the ordered bundle stays the same.
  if (merge) {
    const key = [...picked].join(",");
    if (bench.dataset.merge === key) {
      for (const button of bench.querySelectorAll("[data-bench]"))
        button.disabled = !x && button.dataset.bench !== "merge";
      return;
    }
    bench.dataset.merge = key;
  } else delete bench.dataset.merge;
  exportText = merge ? bundle(files) : !x ? "" : sample ? runnable(x) : x.code;
  const title = merge
    ? "cp_bundle.hpp"
    : !x
      ? ""
      : sample
        ? x.id + ".cpp"
        : fileName(x);
  const selected = files.length
    ? `<div class="picked">${files.map((t) => `<button data-remove="${t.id}" title="移除 ${fileName(t)}">${fileName(t)} ×</button>`).join("")}</div>`
    : "";
  bench.innerHTML = `<div class="row"><span class="caption">${icon("code", 18)} ${title || "模板预览"}</span>${x && !merge ? `<a href="#${x.id}">查看讲解 ↗</a>` : ""}</div>
    <div class="tabs">${[
      ["source", "完整源码", x],
      ["sample", "可运行示例", x],
      ["merge", "合并预览 · " + files.length, files.length],
    ]
      .map(
        ([id, label, enabled]) =>
          `<button data-bench="${id}" aria-pressed="${mode === id}" ${enabled ? "" : "disabled"}>${label}</button>`,
      )
      .join("")}</div>
    ${selected}
    ${
      exportText
        ? `<div class="row export"><small>${exportText.trimEnd().split("\n").length} 行 · ${sample ? "包含 main" : merge ? "共享依赖已去重" : "已展开依赖"}</small><div class="actions"><button class="primary" data-export="copy">${icon("copy", 16)}${merge ? "复制合并代码" : "复制代码"}</button><button data-export="file" data-name="${title}">下载 ${sample ? ".cpp" : ".hpp"}</button></div></div>
    <pre tabindex="0">${highlight(exportText)}</pre>`
        : "<p>选择一个模板查看源码。</p>"
    }`;
}
function inspect(id) {
  previewId = id;
  if (benchMode === "merge") benchMode = "source";
  preview();
}
function selectFile(id, active) {
  if (active) picked.add(id);
  else picked.delete(id);
  write("picked", [...picked]);
  const box = document.querySelector(`[data-pick="${id}"]`);
  if (box) box.checked = active;
  benchMode = picked.size ? "merge" : "source";
  preview();
}
function runnable(x) {
  return (
    x.code +
    "\nint main() {\n    " +
    x.example.replaceAll("\n", "\n    ") +
    "\n}\n"
  );
}
wideScreen.addEventListener("change", () => {
  if (!current) preview();
});
function listing(xs) {
  if (tab === "templates") return fileList(xs);
  const buckets =
    input.value || $("#sort").value !== "default"
      ? [[input.value ? "搜索结果" : groups[group], xs]]
      : Object.keys(groups)
          .slice(1)
          .map((k) => [groups[k], xs.filter((x) => x.category === k)]);
  const bar =
    tab === "saved"
      ? `<div class="actions"><button class="primary" data-pack="copy">复制当前 ${xs.length} 份模板</button><button data-pack="file">下载合并头文件</button></div>`
      : "";
  return (
    bar +
    buckets
      .filter(([, a]) => a.length)
      .map(
        ([title, a]) =>
          `<section class="bucket"><h2>${icon("core")} ${title} <small>${a.length}</small></h2><div class="panel">${a.map((x) => `<div class="entry"><a href="${urlFor(x)}">${done.has(x.id) ? icon("check", 15) : ""}${x.title}</a><code>${fileName(x)}</code><span class="complexity">${x.cost}</span>${badge(x)}<div class="entry-tools"><button data-inspect="${x.id}" aria-controls="bench" title="预览 ${fileName(x)}">${icon("code", 17)}</button><button data-quick="${x.id}" title="复制 ${fileName(x)}">${icon("copy", 16)}</button>${favorite(x)}</div></div>`).join("")}</div></section>`,
      )
      .join("")
  );
}
// Build once so typing only scans normalized strings, never the C++ sources.
const normalize = (s) => s.toLowerCase().replace(/[\s_./-]+/g, "");
const searchIndex = new Map(
  catalog.map((x) => {
    const solutions = x.solutions?.map((v) => v.title).join(" ") || "";
    const names = [
      x.id,
      fileName(x),
      x.title,
      x.name,
      x.api.entry,
      ...(x.aliases ?? []),
      ...recipes.filter((v) => recipeFor(v, x)).map((v) => v.title),
      ...(x.solutions || []).map((s) => s.problem),
    ];
    const fields = [
      ...names,
      x.path,
      x.desc,
      x.idea,
      x.note,
      x.example,
      x.tip,
      x.origin,
      x.problem,
      groups[x.category],
      String(x.rating),
      solutions,
      x.solutions ? "实战题解" : "",
    ];
    return [
      x,
      { names: names.map(normalize), text: fields.map(normalize).join(" ") },
    ];
  }),
);
function render() {
  document
    .querySelectorAll("nav a")
    .forEach((a) => a.classList.toggle("active", a.hash === "#" + tab));
  const terms = input.value.trim().split(/\s+/).map(normalize).filter(Boolean);
  const pool = catalog.filter(
    (x) =>
      (tab !== "saved" || saved.has(x.id)) &&
      terms.every((q) => searchIndex.get(x).text.includes(q)),
  );
  const byGroup = (x) => group === "all" || x.category === group,
    byLevel = (x) => !level || band(x) === level;
  $("#rating").value = level;
  $("aside").innerHTML =
    '<h3>目录</h3><div class="filters">' +
    Object.entries(groups)
      .map(
        ([k, v]) =>
          `<button data-group="${k}" class="${group === k ? "active" : ""}">${v}<small>${pool.filter((x) => byLevel(x) && (k === "all" || x.category === k)).length}</small></button>`,
      )
      .join("") +
    "</div>";
  $("#indexes").hidden = tab !== "library";
  const xs = pool.filter((x) => byGroup(x) && byLevel(x));
  const cmp = {
    low: (a, b) => a.rating - b.rating,
    high: (a, b) => b.rating - a.rating,
    az: (a, b) => a.name.localeCompare(b.name),
  }[$("#sort").value];
  if (cmp) xs.sort(cmp);
  else if (terms.length) {
    const key = terms.join("");
    const score = (x) => {
      const names = searchIndex.get(x).names;
      if (names.includes(key)) return 0;
      if (names.some((n) => n.startsWith(key))) return 1;
      if (names.some((n) => n.includes(key))) return 2;
      return 3;
    };
    xs.sort((a, b) => score(a) - score(b));
  }
  home.dataset.tab = tab;
  shown = xs;
  const listTop =
    current === null && tab === "templates" && $("#cards .filelist")?.scrollTop;
  $("#cards").innerHTML = xs.length
    ? tab === "road"
      ? training(xs)
      : listing(xs)
    : `<section class="empty">${tab === "saved" && !saved.size ? "还没有收藏。点击模板右上角的书签即可保存。" : "没有匹配的模板，请调整筛选条件。"}<button data-reset>查看全部模板</button></section>`;
  if (listTop && previewId && shown.some((x) => x.id === previewId))
    $("#cards .filelist").scrollTop = listTop;
  preview();
}
function highlight(code) {
  return esc(code).replace(
    /\/\*[\s\S]*?\*\/|\/\/[^\n]*|"[^"\n]*"|\b(?:if|else|for|while|return|struct|class|auto|int|long|const|void|template|typename|bool|using|namespace|static|constexpr|true|false|break|continue|explicit|unsigned|public|private|double|size_t|include|define|ifndef|endif)\b|\b\d+\b/g,
    (s) =>
      `<span class="${s[0] == "/" ? "comment" : s[0] == '"' ? "str" : /^\d/.test(s) ? "num" : "kw"}">${s}</span>`,
  );
}
function guide() {
  $("#detail").innerHTML =
    `<div class="heading"><h2>使用指南</h2><button data-close title="关闭">×</button></div><div class="content"><h3>复制与提交</h3><p>将完整模板粘贴在 main 前，再把调用示例放进 main。按 C++23 编译。模板统一使用 <code>namespace cp</code>，例如 <code>cp::UnionFind d(n);</code>。默认下标和排名从 0 开始，序列使用左闭右开区间。二维查询请核对各篇的边界约定。头文件已展开本地依赖。收藏多份模板后，在「我的收藏」里按当前筛选结果合并复制或下载，自动去掉重复的标准头和共享实现。</p><h3>模板库</h3><p>在搜索框用上下方向键切换文件。勾选多份模板可以跨分类合并，筛选不丢失选择。合并预览会自动展开并去重共享依赖，点文件名旁的 × 移除。</p><h3>多测复用</h3><p>每组数据在局部作用域创建对象，节点池和版本编号随对象一起释放。带修莫队会修改传入数组。</p><h3>Compro Snippet from File</h3><p>把 VS Code 扩展的 snippetDirectory 设为仓库中 snippets 的绝对路径，snippetExtensions 设为 ["hpp"]。重新打开编辑器后运行 Insert snippet。</p><h3>训练与搜索</h3><p>CF 评分为建议学习难度，并非官方题目评分。训练路线按阶段分组，勾选已掌握的算法。进度、主题和收藏只保存在当前浏览器。搜索“实战题解”可以集中查看带输入输出的完整程序。文件名可省略下划线，也可以直接输入 CF1100F。按 / 或 Ctrl / ⌘ + K 搜索，Esc 关闭详情。</p></div>`;
  if (!dialog.open) dialog.showModal();
  dialog.scrollTop = 0;
}
const byId = new Map(catalog.map((x) => [x.id, x]));
function solutionCode(x, i) {
  const sol = x.solutions[i];
  return bundle(sol.headers.map((id) => byId.get(id))) + "\n" + sol.body;
}
function recipeFor(r, x) {
  return r.headers.includes(x.id) || r.topics?.includes(x.id);
}
function comparisons(x) {
  return (x.solutions ?? [])
    .map((sol) => {
      const others = [...solutionsByHash.values()].filter(
        (item) => item.sol.problem === sol.problem,
      );
      if (others.length < 2) return "";
      const label = sol.title.startsWith("Library Checker · ")
        ? sol.title.split(" · ")[1]
        : sol.title.split(" · ")[0];
      return `<p>同题对照 · ${esc(label)}　${others.map((item) => `<a href="#solution/${item.sol.id}">${esc(item.x.title)}</a>`).join("　")}</p>`;
    })
    .join("");
}
function recipePanel(x) {
  const links = recipes
    .map((r, i) =>
      recipeFor(r, x)
        ? `<details class="chooser"><summary>${r.title}</summary><div><p>${r.headers.map((id) => `<a href="#${id}">${fileName(byId.get(id))}</a>`).join(" + ")}</p><pre tabindex="0">${highlight(r.body)}</pre><div class="actions"><button data-recipe="${i}">复制可运行组合</button></div></div></details>`
        : "",
    )
    .join("");
  return links ? `<h2>组合用法</h2>${links}` : "";
}
function codePanel(x, mode) {
  const options = [
    ["sample", "模板示例"],
    ["source", fileName(x)],
  ];
  if (x.deps.length) options.push(["expanded", "展开依赖"]);
  if (x.solutions) options.push(["solution", "实战题解"]);
  const solving = mode.startsWith("solution");
  const index = solving ? Number(mode.split("-")[1] || 0) : 0;
  const sol = solving ? x.solutions[index] : null;
  const own =
    x.deps.map((id) => `#include "${id}.hpp"\n`).join("") +
    x.own.map((i) => chunks[i]).join("");
  const text = sol
    ? sol.body
    : mode === "source"
      ? own
      : mode === "expanded"
        ? x.code
        : x.example;
  const links =
    !sol && x.deps.length
      ? `<p>复用 ${x.deps.map((id) => `<a href="#${id}">${byId.get(id).title}</a>`).join("、")}。复制完整模板和下载时自动展开。</p>`
      : "";
  const selector =
    sol && x.solutions.length > 1
      ? `<div class="actions">${x.solutions.map((s, i) => `<button data-mode="solution-${i}" aria-pressed="${i === index}">${s.title.split(" · ")[0]}</button>`).join("")}</div>`
      : "";
  const details = sol
    ? `${selector}<div class="solution"><strong>${sol.title}</strong><p>${sol.idea}</p>${sol.headers.length > 1 ? `<p>复制时一并展开 ${sol.headers.map((id) => `<a href="#${id}">${byId.get(id).title}</a>`).join("、")}</p>` : ""}<div class="exercises">${exercises({ problem: sol.problem })}</div><details><summary>自测输入与输出 · ${sol.cases.length} 组</summary>${sol.cases.map(([stdin, out], i) => `<p>输入 ${i + 1}</p><pre>${esc(stdin)}</pre><p>预期输出</p><pre>${esc(out)}</pre>`).join("")}</details></div>`
    : "";
  $("#snippet").innerHTML =
    `<div class="tabs">${options.map(([key, name]) => `<button data-mode="${key}" class="${(solving ? "solution" : mode) === key ? "active" : ""}">${name}</button>`).join("")}</div>
    ${links}${details}<pre tabindex="0">${highlight(text)}</pre>
    ${
      sol
        ? `<div class="actions"><button class="primary" data-solution="${index}">复制完整题解</button><button data-cpp="${index}">下载 .cpp</button></div><small>展示调用代码，复制和下载时自动展开模板。${sol.officialCases ? `已通过 Library Checker 的 ${sol.officialCases} 组官方数据本地验证` : "使用自测数据本地验证"}，未提交在线评测。</small>`
        : `
  <div class="actions"><button class="primary" data-copy="${x.id}">${icon("copy", 16)}复制完整模板</button><button data-run="${x.id}">复制可运行示例</button><button data-example="${x.id}">复制示例</button><button data-download="${x.id}">下载</button></div>
  <small>可运行示例包含全部依赖及 main，使用 C++23。断言通过时无输出。</small>`
    }`;
}
function mastery(x) {
  return `<button data-master aria-pressed="${done.has(x.id)}">${done.has(x.id) ? "✓ 已掌握" : "标记为已掌握"}</button>`;
}
function apiPanel(x) {
  const { entry, calls } = x.api;
  const sequence = [entry, ...calls]
    .map((name) => `<code>${esc(name)}</code>`)
    .join(" → ");
  return `<div class="api">
    <strong>常用调用</strong>
    <div class="sequence">${sequence}</div>
    </div>`;
}
function waveletLab() {
  const pos = $("#wm-pos"),
    value = $("#wm-value"),
    left = $("#wm-left"),
    right = $("#wm-right"),
    rank = $("#wm-k");
  function update() {
    let row = [4, 1, 4, 2, 7, 1, 6, 3].map((v) => ({ v }));
    if (pos) row.splice(+pos.value, 0, { v: +value.value, added: true });
    let l = +left.value;
    right.min = l + 1;
    let r = +right.value;
    rank.max = r - l - 1;
    let k = +rank.value,
      answer = 0;
    const cells = (render) =>
      `<div class="cells">${row.map((item, i) => `<span class="${i >= l && i < r ? "chosen" : ""} ${item.added ? "inserted" : ""}">${render(item.v)}</span>`).join("")}</div>`;
    let html = `<b>查询 [${l}, ${r})，k = ${k}</b>${cells((x) => x)}`;
    for (let bit = 2; bit >= 0; --bit) {
      const digit = (x) => (x >> bit) & 1;
      const zero = row.filter((x) => !digit(x.v)),
        one = row.filter((x) => digit(x.v));
      const ones = (i) => row.slice(0, i).filter((x) => digit(x.v)).length;
      const a = ones(l),
        b = ones(r),
        count = r - l - b + a,
        goRight = k >= count;
      html += `<div>第 ${bit} 位 · [${l}, ${r}) 内有 ${count} 个 0</div>${cells(digit)}`;
      if (pos) {
        const i = row.findIndex((x) => x.added),
          s = ones(i),
          v = digit(row[i].v);
        html += `<small>插入位置 ${i} → ${v ? zero.length + s : i - s}（${v ? "零数 " + zero.length + " + 前缀一数 " + s : "前缀零数 " + (i - s)}）</small><br>`;
      }
      if (goRight) {
        l = zero.length + a;
        r = zero.length + b;
        k -= count;
        answer += 1 << bit;
      } else {
        l -= a;
        r -= b;
      }
      html += `<small>选 ${Number(goRight)} → [${l}, ${r})，k = ${k}</small><hr>`;
      row = zero.concat(one);
    }
    $("#wm-result").innerHTML = html + `<strong>答案为 ${answer}</strong>`;
  }
  for (const slider of [pos, value, left, right, rank])
    if (slider) slider.oninput = update;
  update();
}
function rankLab() {
  const sample = [4, 1, 4, 2, 7, 1, 6, 3];
  const keys = [...new Set(sample)].sort((a, b) => a - b);
  const [left, right, rank] = ["left", "right", "rank"].map((id) =>
    $("#lab-" + id),
  );
  function update() {
    const l = +left.value;
    right.min = l + 1;
    const r = +right.value;
    rank.max = r - l - 1;
    let k = +rank.value,
      lo = 0,
      hi = keys.length;
    const part = sample.slice(l, r);
    const steps = [];
    while (hi - lo > 1) {
      const mid = (lo + hi) >> 1,
        cut = keys[mid];
      const prefix = (end) =>
        sample.slice(0, end).filter((x) => x >= keys[lo] && x < cut).length;
      const a = prefix(l),
        b = prefix(r),
        c = b - a;
      const goLeft = k < c;
      steps.push(
        `<li>左侧 [${keys[lo]}, ${cut}) 有 ${b} − ${a} = ${c} 项。<br>k = ${k}，${goLeft ? "向左，排名不变" : "向右，扣除 " + c + " 项"}。</li>`,
      );
      if (goLeft) hi = mid;
      else {
        lo = mid;
        k -= c;
      }
    }
    $("#lab-result").innerHTML =
      `<div class="cells">${sample.map((x, i) => `<span class="${l <= i && i < r ? "chosen" : ""}">${x}</span>`).join("")}</div><b>[${l}, ${r}) 内 k = ${rank.value}，答案为 ${keys[lo]}</b><ol>${steps.join("")}</ol>排序核对　${part.sort((a, b) => a - b).join(" · ")}`;
  }
  for (const slider of [left, right, rank]) slider.oninput = update;
  update();
}
function tagLab() {
  const ops = {
    add: [1, 3, "加 3"],
    mul: [2, 0, "乘 2"],
    set: [0, 5, "覆盖为 5"],
  };
  function update() {
    const [a, b, first] = ops[$("#first-op").value],
      [c, d, last] = ops[$("#second-op").value];
    const xs = [1, 2, 4, 7],
      ys = xs.map((x) => a * x + b),
      zs = ys.map((y) => c * y + d);
    const cells = (title, row) =>
      `<div>${title}<div class="cells">${row.map((x) => `<span>${x}</span>`).join("")}<span class="chosen">Σ ${row.reduce((s, x) => s + x, 0)}</span></div></div>`;
    $("#tag-result").innerHTML =
      cells("初始区间", xs) +
      cells(first, ys) +
      cells(last, zs) +
      `<b>合成标记　${c * a}x + ${c * b + d}</b><p>新标记 f 作用在旧标记 g 之后。composition(f, g) = f(g(x))，所以区间和变为 ${c * a} × 14 + ${c * b + d} × 4 = ${zs.reduce((s, x) => s + x, 0)}。</p>`;
  }
  $("#first-op").onchange = $("#second-op").onchange = update;
  update();
}
function jumpLab() {
  const to = [1, 2, 3, 4, 2],
    w = [3, 1, 4, 1, 5];
  function update() {
    let v = +$("#jump-start").value,
      k = +$("#jump-steps").value,
      sum = 0;
    const steps = [];
    let next = to,
      weight = w;
    for (let size = 1; size <= k; size *= 2) {
      if (k & size) {
        steps.push(
          `<li>走 ${size} 步　${v} → ${next[v]}，累加 ${weight[v]}</li>`,
        );
        sum += weight[v];
        v = next[v];
      }
      weight = weight.map((x, i) => x + weight[next[i]]);
      next = next.map((i) => next[i]);
    }
    const start = +$("#jump-start").value;
    const path = [];
    let u = start;
    while (!path.includes(u)) {
      path.push(u);
      u = to[u];
    }
    const depth = path.indexOf(u);
    $("#jump-result").innerHTML =
      `<b>从 ${$("#jump-start").value} 出发走 ${k} 步</b><ol>${steps.join("")}</ol>终点 ${v}，累计权值 ${sum}<p>${depth ? "起点在环外" : "起点在环内"} · 入环点 ${u} · 到环距离 ${depth} · 环长 ${path.length - depth}</p>`;
  }
  $("#jump-start").oninput = $("#jump-steps").oninput = update;
  update();
}
function versionLab(x) {
  const left = $("#copy-l"),
    right = $("#copy-r"),
    multiply = $("#copy-multiply");
  const original = [1, 2, 3, 4, 5, 6, 7, 8];
  const dst = original.map((v) => v + 4);
  function update() {
    const l = +left.value;
    right.min = l;
    const r = +right.value;
    const src = multiply.checked ? original.map((v) => v * 2) : original;
    const inside = (i) => i >= l && i < r;
    const result = dst.map((v, i) => (inside(i) ? src[i] : v));
    const row = (name, a, highlight) =>
      `<div>${name}<div class="cells">${a.map((v, i) => `<span class="${highlight(i) ? "chosen" : ""}">${v}</span>`).join("")}</div></div>`;
    const blocks = [];
    function visit(a, b) {
      if (l === r || b <= l || a >= r) blocks.push(`A[${a},${b})`);
      else if (l <= a && b <= r) blocks.push(`B[${a},${b})`);
      else {
        const m = (a + b) / 2;
        visit(a, m);
        visit(m, b);
      }
    }
    visit(0, 8);
    const joins = blocks.length - 1;
    // 这里只有整段修改过的版本才有根标记。直接复用整棵树无需下传。
    const tagged = joins
      ? blocks.filter((v) => multiply.checked || v.startsWith("A")).length
      : 0;
    const op = x.id === "persistent_affine" ? "copy" : "copy_range";
    $("#copy-result").innerHTML =
      `<b>${op}(A, B, ${l}, ${r})</b>` +
      row("A · 原数组各项加 4", dst, (i) => !inside(i)) +
      row(
        multiply.checked ? "B · 原数组各项乘 2" : "B · 未修改的原数组",
        src,
        inside,
      ) +
      row("新版本 · 高亮部分来自 B", result, inside) +
      `<b>区间总和 ${result.reduce((a, b) => a + b, 0)}</b><p>从两棵树中选取的整段</p><code>${blocks.join(" + ")}</code>
       <p id="copy-cost">新增 ${joins + tagged} 个节点。${joins ? `合并边界需要 ${joins} 个父节点，另有 ${tagged} 个子树根需要补上祖先标记。其余子树直接共享。` : "整棵树直接使用旧根。"}</p>`;
  }
  left.oninput = right.oninput = multiply.oninput = update;
  update();
}
function timelineLab() {
  const intervals = [
    ["A–B", 0, 6],
    ["B–C", 1, 8],
    ["A–C", 3, 7],
  ];
  const slider = $("#time-step");
  function update() {
    const t = +slider.value;
    const active = intervals.filter(([, l, r]) => l <= t && t < r);
    const path = [];
    for (let size = 8; size; size >>= 1) {
      const l = Math.floor(t / size) * size,
        r = l + size;
      const here = active
        .filter(([, a, b]) => {
          const parent = Math.floor(t / (size * 2)) * size * 2;
          return (
            a <= l &&
            r <= b &&
            (size === 8 || a > parent || b < parent + 2 * size)
          );
        })
        .map(([name]) => name);
      path.push(
        `<li>[${l}, ${r})　${here.length ? "加入 " + here.join("、") : "无新增约束"}</li>`,
      );
    }
    $("#time-result").innerHTML =
      intervals
        .map(
          ([name, l, r]) =>
            `<div>${name} · [${l}, ${r})<div class="cells">${Array.from({ length: 8 }, (_, i) => `<span class="${l <= i && i < r ? "chosen" : ""} ${i === t ? "cursor" : ""}">${i}</span>`).join("")}</div></div>`,
        )
        .join("") +
      `<b>时刻 ${t} · ${active.length === 3 ? "三条边组成奇环，无法二染色" : "可以二染色"}</b><ol>${path.join("")}</ol><p>离开当前节点时，撤销在该节点加入的约束。</p>`;
  }
  slider.oninput = update;
  update();
}
function matrixLab() {
  const split = $("#matrix-cut"),
    sample = $("#matrix-word");
  // Run the single-character DP from every start state to get a segment matrix.
  function transitions(word) {
    return Array.from({ length: 5 }, (_, i) => {
      let row = Array(5).fill(Infinity);
      row[i] = 0;
      for (const c of word) {
        const next = Array(5).fill(Infinity);
        for (let j = 0; j <= 4; j++) {
          next[j] = Math.min(next[j], row[j] + 1);
          if (c === "6" && j >= 3) continue;
          const k = c === "2017"[j] ? j + 1 : j;
          next[k] = Math.min(next[k], row[j]);
        }
        row = next;
      }
      return row;
    });
  }
  const fmt = (x) => (Number.isFinite(x) ? x : "∞");
  function update() {
    const word = sample.value;
    split.max = word.length;
    const k = Number(split.value);
    const l = word.slice(0, k),
      r = word.slice(k);
    const left = transitions(l)[0],
      right = transitions(r).map((row) => row[4]);
    const cost = left.map((v, i) => v + right[i]),
      best = Math.min(...cost);
    const cell = (v, i) =>
      `<td class="${cost[i] === best && Number.isFinite(best) ? "opt" : ""}">${fmt(v)}</td>`;
    const row = (name, vs) =>
      `<tr><th scope="row">${name}</th>${vs.map(cell).join("")}</tr>`;
    $("#matrix-result").innerHTML =
      `<p>左段 <code>${esc(l) || "ε"}</code>　右段 <code>${esc(r) || "ε"}</code></p>
    <table><thead><tr><th>状态</th>${["ε", "2", "20", "201", "2017"].map((x) => `<th scope="col">${x}</th>`).join("")}</tr></thead>
    <tbody>${row("左段", left)}${row("右段", right)}${row("合计", cost)}</tbody></table>
    <p><strong>${Number.isFinite(best) ? "最少删除 " + best + " 个字符" : "无法保留 2017，答案为 -1"}</strong></p>`;
  }
  split.oninput = sample.onchange = update;
  update();
}
function xorLab() {
  const a = [5, -8, 4, -2, 3, -6, 2, -1],
    controls = $("#xor-buttons");
  let mask = 0;
  function update() {
    const order = a.map((_, i) => i ^ mask);
    let best = 0,
      l = 0,
      r = 0;
    for (let i = 0; i < a.length; i++) {
      let total = 0;
      for (let j = i; j < a.length; j++) {
        total += a[order[j]];
        if (total > best) {
          best = total;
          l = i;
          r = j + 1;
        }
      }
    }
    for (const button of controls.querySelectorAll("[data-bit]"))
      button.setAttribute(
        "aria-pressed",
        String(Boolean(mask & (1 << Number(button.dataset.bit)))),
      );
    const cells = (values, highlight = false) =>
      `<div class="cells">${values.map((v, i) => `<span class="${highlight && i >= l && i < r ? "chosen" : ""}">${v}</span>`).join("")}</div>`;
    $("#xor-result").innerHTML =
      `<strong>mask = ${mask}（${mask.toString(2).padStart(3, "0")}）</strong>
    <p>原数组</p>${cells(a)}
    <p>每个位置读取的原下标 i xor mask</p>${cells(order)}
    <p>重排后 · 高亮为最优子段</p>${cells(
      order.map((i) => a[i]),
      true,
    )}
    <b>[${l}, ${r}) 的和为 ${best}</b>`;
  }
  controls.onclick = (event) => {
    const b = event.target.closest("button");
    if (!b) return;
    event.stopPropagation();
    mask =
      b.dataset.bit === undefined ? 0 : mask ^ (1 << Number(b.dataset.bit));
    update();
  };
  update();
}
function catTreeLab() {
  const a = "ABCDEFGH",
    left = $("#dst-l"),
    right = $("#dst-r");
  function update(event) {
    if (+left.value >= +right.value) {
      if (event?.target === left) right.value = +left.value + 1;
      else left.value = +right.value - 1;
    }
    const l = +left.value,
      r = +right.value;
    const h = 31 - Math.clz32(l ^ (r - 1));
    const mid = h < 0 ? r : ((l >> h) + 1) << h;
    const cells = [...a]
      .map((letter, i) => {
        const side = i < l || i >= r ? "" : i < mid ? "chosen" : "dst-right";
        return `<span class="${side}">${letter}</span>`;
      })
      .join("");
    const detail =
      h < 0
        ? "单点区间，直接取值。"
        : `最高不同位 h = ${h}，分割点 m = ${mid}。<br>左后缀 [${l},${mid}) · ${a.slice(l, mid)}　右前缀 [${mid},${r}) · ${a.slice(mid, r)}`;
    $("#dst-result").innerHTML =
      `<strong>[${l},${r}) → ${a.slice(l, r)}</strong><div class="cells">${cells}</div>${detail}`;
  }
  left.oninput = right.oninput = update;
  update();
}
function experiment(x) {
  if (x.id === "disjoint_sparse_table")
    return `<h2>猫树怎样拆分查询区间</h2><div class="rank-lab">
    <p>拖动端点，把选中的字母按原顺序拼起来。观察 l 与 r−1 的最高不同位怎样决定分割点。</p>
    <label>左端 l<input id="dst-l" type="range" min="0" max="7" value="1"></label>
    <label>右端 r<input id="dst-r" type="range" min="1" max="8" value="7"></label>
    <div id="dst-result" aria-live="polite"></div></div>`;
  if (x.id === "xor_segtree")
    return `<h2>翻转下标位，观察最大子段和</h2><div class="rank-lab">
    <p>每次切换第 k 位，连续的两组长度 2^k 的元素互换。再次切换同一位即可撤销。</p>
    <div class="actions" id="xor-buttons">${[0, 1, 2].map((k) => `<button data-bit="${k}">第 ${k} 位</button>`).join("")}<button>重置</button></div>
    <div id="xor-result" aria-live="polite"></div></div>`;
  if (x.id === "tropical_matrix")
    return `<h2>枚举分割处的中间状态</h2><div class="rank-lab">
  <p>保留子序列 2017，且不能出现子序列 2016。拖动分割点，看最优路径在哪个状态交接。</p>
  <label>字符串<select id="matrix-word"><option>201676</option><option>20162017</option><option>2017</option><option>2016</option></select></label>
  <label>分割点<input type="range" min="0" max="6" value="3" id="matrix-cut"></label>
  <div id="matrix-result" aria-live="polite"></div>
  <small>每列对应已匹配的前缀，ε 为空。左段从空前缀出发，右段从本列走到 2017。∞ 表示不可达。</small></div>`;
  if (["persistent_affine", "persistent_lazy_segtree"].includes(x.id))
    return `<h2>从两个版本拼出新数组</h2><div class="rank-lab split-lab"><p>原数组为 1 到 8。拖动端点，将 B 的一段复制到 A 的同一位置。原版本保持不变。</p>
 <label>左端 l<input type="range" id="copy-l" min="0" max="8" value="2"></label>
 <label>右端 r<input type="range" id="copy-r" min="0" max="8" value="6"></label>
 <label><input id="copy-multiply" type="checkbox" checked>给 B 整段乘 2，保留根标记</label>
 <div id="copy-result" aria-live="polite"></div></div>`;
  if (["time_segment_tree", "rollback_parity"].includes(x.id))
    return `<h2>沿时间树检查生效的边</h2><div class="rank-lab split-lab"><p>每条边要求两端异色。实色方格表示生效，描边列是选中的时刻。观察根到叶路径上在哪一层加入每条边。</p>
 <label>时刻 t<input id="time-step" type="range" min="0" max="7" value="3"></label>
 <div id="time-result" aria-live="polite"></div></div>`;

  if (
    ["lazy_segtree", "affine_sum", "lazy_treap", "dual_segtree"].includes(x.id)
  ) {
    return `<h2>懒标记的复合顺序</h2><div class="rank-lab">
 ${["first", "second"].map((name, i) => `<label>第 ${i + 1} 次操作<select id="${name}-op"><option value="add">加 3</option><option value="mul" ${i ? "selected" : ""}>乘 2</option><option value="set">覆盖为 5</option></select></label>`).join("")}
 <div id="tag-result" aria-live="polite"></div></div>`;
  }
  if (x.category === "jump")
    return `<h2>把步数拆成二次幂</h2><div class="rank-lab"><p>后继为 [1,2,3,4,2]，离开各点时加上 [3,1,4,1,5]。从低位开始跳，每次都用当前落点查下一块。</p>
 <label>起点<input type="range" min="0" max="4" value="0" id="jump-start"></label>
 <label>步数<input type="range" min="0" max="63" value="13" id="jump-steps"></label>
 <div id="jump-result" aria-live="polite"></div></div>
 <p>要枚举各环或计算两点间的有向距离，可用 <a href="https://darrenhp.github.io/cp_graph/#functional_graph">CP Graph · FunctionalGraph ↗</a>。</p>`;
  if (["wavelet_matrix", "dynamic_wavelet_matrix"].includes(x.id)) {
    const dynamic = x.id === "dynamic_wavelet_matrix",
      n = dynamic ? 9 : 8;
    return `<h2>小波矩阵如何追踪第 k 小</h2><div class="rank-lab"><p>只看低三位。实色表示本层查询范围，每层先排 0，再排 1，组内保持顺序。${dynamic ? "描边标出新插入的元素。" : ""}</p>
    ${dynamic ? '<label>插入位置<input id="wm-pos" type="range" min="0" max="8" value="2"></label><label>插入值<input id="wm-value" type="range" min="0" max="7" value="5"></label>' : ""}
    <label>左端 l<input id="wm-left" type="range" min="0" max="${n - 1}" value="0"></label>
    <label>右端 r<input id="wm-right" type="range" min="1" max="${n}" value="${n}"></label>
    <label>排名 k<input id="wm-k" type="range" min="0" max="${n - 1}" value="3"></label>
    <div id="wm-result" aria-live="polite"></div></div>`;
  }
  if (!["chairman", "parallel_bs"].includes(x.id)) return "";
  return `<h2>用主席树追踪第 k 小</h2><div class="rank-lab"><p>拖动端点与排名。每一步用两个前缀版本相减，计算左半值域有多少项。</p>
 ${[
   ["left", "左端 l", 0, 7, 1],
   ["right", "右端 r", 2, 8, 7],
   ["rank", "排名 k", 0, 5, 2],
 ]
   .map(
     ([id, label, min, max, value]) =>
       `<label>${label}<input id="lab-${id}" type="range" min="${min}" max="${max}" value="${value}"></label>`,
   )
   .join("")}
 <div id="lab-result" aria-live="polite"></div></div>`;
}
function show(x) {
  const section = catalog.filter((v) => v.category === x.category);
  const index = section.indexOf(x);
  const link = (item, prefix) =>
    item ? `<a href="${urlFor(item)}">${prefix} ${item.title}</a>` : "";
  const origin = x.origin.startsWith("hitonanode/")
    ? `<a href="https://github.com/hitonanode/cplib-cpp/blob/d6b5225cd27427b4c99ac6d3579df42f0d4dd9f6/${x.origin.split("/").slice(2).join("/")}" target="_blank" rel="noopener">${x.origin} · MIT ↗</a>`
    : x.origin;
  reader.innerHTML = `<div class="toc panel"><a class="back" href="#${tab}">← 返回${tab === "road" ? "训练题单" : tab === "saved" ? "我的收藏" : tab === "templates" ? "模板库" : "数据结构算法库"}</a><h3>${groups[x.category]}</h3><div>${section.map((v) => `<a class="${x === v ? "active" : ""}" href="${urlFor(v)}">${v.title}</a>`).join("")}</div></div>
  <article class="paper panel"><div class="crumb"><a href="#library">数据结构算法库</a>　/　${groups[x.category]}</div>
  <div class="row"><h1>${x.title}</h1>${favorite(x)}</div>
  <div class="meta">${badge(x)} <span>${x.cost}</span> <a class="file" target="_blank" rel="noopener" href="https://github.com/darrenhp/cp_ds/blob/main/${x.path}">${fileName(x)} ↗</a></div>
  <div class="actions">${mastery(x)}<button data-scroll="practice">相关练习 ↓</button><button data-scroll="snippet">代码示例 ↓</button><a href="https://oi-wiki.org/ds/" target="_blank" rel="noopener">OI Wiki ↗</a></div>
  <p class="note">${x.desc}</p>
  ${x.solutions ? `<div class="actions">${x.solutions.map((s, i) => `<button data-mode="solution-${i}" data-reveal>${s.title} ↗</button>`).join("")}</div>` : ""}
  ${comparisons(x)}
  ${["line_container", "li_chao", "rollback_li_chao"].includes(x.id) ? `<p>直线维护对照　<a href="#solution/line_container">只插入整线</a>　<a href="#solution/rollback_li_chao">限制横坐标</a>　<a href="#solution/rollback_li_chao_cf678f">允许删除</a></p>` : ""}
  ${apiPanel(x)}
  <h2>思路与推导</h2><p>${esc(x.idea)}</p>
  <h2>适用条件与边界</h2><p>${esc(x.note)}</p>
  <h2>建模与实现</h2><p>${esc(x.tip)}</p>

  ${recipePanel(x)}
  ${experiment(x)}
  <hr><h2 id="practice">相关练习与拓展</h2><div class="exercises">${exercises(x, true)}</div>
  <div class="origin">${x.name} · ${origin}</div>
  <div class="row more">${link(section[index - 1], "←")}${link(section[index + 1], "下一篇 ·")}</div></article>
  <section class="panel" id="snippet"></section>`;
  if ($("#dst-result")) catTreeLab();
  if ($("#xor-result")) xorLab();
  if ($("#matrix-result")) matrixLab();
  if ($("#copy-result")) versionLab(x);
  if ($("#time-result")) timelineLab();
  if ($("#lab-result")) rankLab();
  if ($("#wm-result")) waveletLab();
  if ($("#tag-result")) tagLab();
  if ($("#jump-result")) jumpLab();
  codePanel(x, tab === "templates" ? "source" : "sample");
  document.title = x.title + " · CP DS";
  const toc = $(".toc"),
    active = $(".toc .active");
  if (toc.scrollHeight > toc.clientHeight)
    toc.scrollTop = Math.max(0, active.offsetTop - toc.clientHeight / 2);
  $(".toc div").scrollLeft = Math.max(0, active.offsetLeft - 80);
}
// Numeric bookmarks refer to the original, one-based catalogue order.
const legacyMap = catalog.map((x) => x.id);
for (const [i, id] of [
  [46, "binary_lifting"],
  [54, "fenwick"],
  [91, "treap"],
  [93, "persistent_lazy_segtree"],
])
  legacyMap.splice(i - 1, 0, id);
function route() {
  const key = resolveId(location.hash.slice(1) || "library");
  const example = solutionsByHash.get(key);
  const x = /^map\/\d+$/.test(key)
    ? byId.get(legacyMap[Number(key.slice(4)) - 1])
    : (example?.x ?? catalog.find((v) => v.id === key));
  if (key === "guide") {
    guide();
    return;
  }
  if (dialog.open) dialog.close();
  const wasReading = !!current;
  if (x && !wasReading) backY = scrollY;
  current = x || null;
  document.body.classList.toggle("reading", !!x);
  home.hidden = !!x;
  reader.hidden = !x;
  if (x) {
    document
      .querySelectorAll("nav a")
      .forEach((a) => a.classList.toggle("active", a.hash === "#" + tab));
    show(x);
    window.scrollTo(0, 0);
    if (example) {
      codePanel(x, "solution-" + example.i);
      $("#snippet").scrollIntoView({ block: "nearest" });
    }
    return;
  }
  reader.replaceChildren();
  document.title = "CP DS · 数据结构算法库";
  const target = ["library", "road", "templates", "saved"].includes(key)
    ? key
    : "library";
  const restore = wasReading && target === tab;
  if (tab !== target) {
    group = "all";
    level = 0;
    input.value = "";
  }
  tab = target;
  render();
  window.scrollTo(0, restore ? backY : 0);
}
function closeDetail() {
  if (dialog.open) {
    dialog.close();
    history.replaceState(null, "", current ? urlFor(current) : "#" + tab);
  } else location.hash = tab;
}
dialog.oncancel = (e) => {
  e.preventDefault();
  closeDetail();
};
window.onhashchange = route;
function download(name, text) {
  const a = document.createElement("a");
  a.href = URL.createObjectURL(new Blob([text], { type: "text/plain" }));
  a.download = name;
  a.click();
  setTimeout(() => URL.revokeObjectURL(a.href), 1000);
}
async function copy(code) {
  try {
    await navigator.clipboard.writeText(code);
  } catch {
    const a = document.createElement("textarea");
    a.value = code;
    (dialog.open ? dialog : document.body).append(a);
    a.select();
    const ok = document.execCommand("copy");
    a.remove();
    if (!ok) {
      notify("复制失败，请手动选择源码");
      return;
    }
  }
  notify("已复制到剪贴板");
}
document.addEventListener("click", (e) => {
  if (e.target === dialog) {
    closeDetail();
    return;
  }
  const a = e.target.closest("nav a,.brand");
  if (a) {
    if (current) return;
    group = "all";
    level = 0;
    input.value = "";
    render();
    return;
  }
  const btn = e.target.closest("button");
  if (!btn) return;
  const d = btn.dataset;
  if (d.kind) {
    fileKind = d.kind;
    previewId = "";
    render();
    $(`[data-kind="${fileKind}"]`).focus({ preventScroll: true });
    return;
  }
  if (d.inspect) {
    inspect(d.inspect);
    if (tab === "templates" && matchMedia("(max-width:1199px)").matches)
      $("#bench").scrollIntoView({ block: "nearest" });
    return;
  }
  if (d.quick) return copy(byId.get(d.quick).code);
  if (d.sample) return copy(runnable(byId.get(d.sample)));
  if (d.remove) return selectFile(d.remove, false);
  if (d.bench) {
    benchMode = d.bench;
    preview();
    $(`[data-bench="${benchMode}"]`).focus({ preventScroll: true });
    return;
  }
  if (d.export)
    return d.export === "copy"
      ? copy(exportText)
      : download(
          d.name,
          (d.name.endsWith(".cpp") ? "" : "#pragma once\n") + exportText,
        );
  if ("recipe" in d) {
    const r = recipes[+d.recipe];
    return copy(bundle(r.headers.map((id) => byId.get(id))) + "\n" + r.body);
  }
  if (d.pack) {
    const items = Array.from(
      document.querySelectorAll("#cards .entry a"),
      (a) => byId.get(a.hash.slice(1)),
    );
    const code = bundle(items);
    return d.pack === "copy"
      ? copy(code)
      : download("cp_bundle.hpp", "#pragma once\n" + code);
  }
  if ("close" in d) return closeDetail();
  if ("reset" in d) {
    fileKind = "全部";
    group = "all";
    level = 0;
    input.value = "";
    location.hash = "library";
    render();
    return;
  }
  if (d.mode && current) {
    codePanel(current, d.mode);
    const selected = d.mode.startsWith("solution")
      ? current.solutions[Number(d.mode.split("-")[1] || 0)]
      : null;
    if (selected || location.hash.startsWith("#solution/"))
      history.replaceState(
        null,
        "",
        selected ? "#solution/" + selected.id : urlFor(current),
      );
    if ("reveal" in d) $("#snippet").scrollIntoView({ block: "nearest" });
    return;
  }
  if ("solution" in d && current)
    return copy(solutionCode(current, +d.solution));
  if ("cpp" in d && current) {
    download(
      current.solutions[+d.cpp].id + ".cpp",
      solutionCode(current, +d.cpp),
    );
    return;
  }
  if ("master" in d && current) {
    const id = current.id;
    done.has(id) ? done.delete(id) : done.add(id);
    write("done", [...done]);
    btn.outerHTML = mastery(current);
    return;
  }
  if (d.scroll) {
    const target = $("#" + d.scroll);
    if (d.scroll === "snippet") codePanel(current, "sample");
    target.scrollIntoView({ block: "nearest" });
    return;
  }
  const filterScroll = Array.from(
    document.querySelectorAll(".filters"),
    (x) => x.scrollLeft,
  );
  if ("pending" in d) pendingOnly = !pendingOnly;
  if (d.group) {
    group = d.group;
    if ($("#layout").getBoundingClientRect().top < 0)
      $("#layout").scrollIntoView();
  }
  if (d.level) level = +d.level;
  if (d.save) {
    saved.has(d.save) ? saved.delete(d.save) : saved.add(d.save);
    write("saved", [...saved]);
    if (current) {
      btn.outerHTML = favorite(current);
      return;
    }
  }
  const x = catalog.find(
    (x) => x.id === (d.example || d.copy || d.download || d.run),
  );

  if (d.run) return copy(runnable(x));
  if (d.copy || d.example) return copy(d.copy ? x.code : x.example);
  if (d.download) return download(fileName(x), "#pragma once\n" + x.code);
  render();
  document
    .querySelectorAll(".filters")
    .forEach((x, i) => (x.scrollLeft = filterScroll[i]));
});
document.onchange = (e) => {
  if (e.target === input || e.target.closest(".rank-lab")) return;
  if (e.target.dataset.pick)
    return selectFile(e.target.dataset.pick, e.target.checked);
  if (e.target.id === "rating") level = Number(e.target.value);
  const id = e.target.dataset.solved;
  if (id) {
    e.target.checked ? solved.add(id) : solved.delete(id);
    write("solved", [...solved]);
    if (!current) render();
    return;
  }
  const key = e.target.dataset.done;
  if (key) {
    e.target.checked ? done.add(key) : done.delete(key);
    write("done", [...done]);
  }
  render();
};
input.oninput = () => {
  fileKind = "全部";
  previewId = "";
  render();
};
document.onkeydown = (e) => {
  if (dialog.open || e.isComposing) return;
  if (
    !current &&
    tab === "templates" &&
    document.activeElement === input &&
    shown.length &&
    ["ArrowDown", "ArrowUp"].includes(e.key)
  ) {
    e.preventDefault();
    const i = shown.findIndex((t) => t.id === previewId);
    inspect(
      shown[
        (i + shown.length + (e.key === "ArrowDown" ? 1 : -1)) % shown.length
      ].id,
    );
    $("#cards [aria-current=true]")?.scrollIntoView({ block: "nearest" });
    return;
  }
  if (current && e.key === "Escape") {
    closeDetail();
    return;
  }
  if (
    (e.key === "/" && document.activeElement !== input) ||
    ((e.ctrlKey || e.metaKey) && e.key === "k")
  ) {
    e.preventDefault();
    if (current) {
      location.hash = tab === "templates" ? "templates" : "library";
      window.addEventListener("hashchange", () => input.focus(), {
        once: true,
      });
    } else {
      input.focus();
      input.select();
    }
  }
};
render();
route();
