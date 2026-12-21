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
  core: "图与并查集",
  paths: "路径与建图",
  tree: "树上算法",
  structure: "连通性与结构",
  flow: "网络流与割",
  matching: "图匹配",
  dynamic: "动态图",
  optimization: "优化与计数",
};
const bands = ["全部分段", "< 2000", "2000 – 2399", "2400 – 2799", "2800 +"];
const band = (x) =>
  x.rating < 2000 ? 1 : x.rating < 2400 ? 2 : x.rating < 2800 ? 3 : 4;
const badge = (x) =>
  `<span class="badge" title="建议学习分数">CF ${x.rating}</span>`;
const esc = (s) =>
  s.replaceAll("&", "&amp;").replaceAll("<", "&lt;").replaceAll(">", "&gt;");
const read = (k, fallback) => {
  try {
    return JSON.parse(localStorage.getItem("graphkit." + k)) ?? fallback;
  } catch {
    return fallback;
  }
};
function write(k, v) {
  try {
    localStorage.setItem("graphkit." + k, JSON.stringify(v));
  } catch {
    notify("当前浏览器无法保存偏好");
  }
}
const saved = new Set(read("saved", [])),
  done = new Set(read("done", []));
let group = "all",
  level = 0,
  tab = "library",
  timer;
const input = $("input"),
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

// Source, target and the highlighted shortest path use the same edge list.
function network() {
  const points = [
    [28, 102],
    [113, 34],
    [133, 144],
    [216, 83],
    [287, 25],
    [316, 151],
    [417, 85],
  ];
  const edges = [
    [0, 1, 5],
    [0, 2, 2],
    [1, 2, 6],
    [1, 3, 4],
    [1, 4, 9],
    [2, 3, 1],
    [2, 5, 8],
    [3, 4, 3],
    [3, 5, 2],
    [3, 6, 7],
    [4, 6, 5],
    [5, 6, 1],
  ];
  const hot = [1, 5, 8, 11];
  let lines = "",
    labels = "";
  edges.forEach(([u, v, w], i) => {
    const [a, b] = points[u],
      [x, y] = points[v],
      on = hot.includes(i);
    lines += `<path d="M${a} ${b}L${x} ${y}" stroke="${on ? "var(--accent)" : "var(--link)"}" stroke-width="${on ? 3 : 1.4}" />`;
    labels += `<text x="${(a + x) / 2}" y="${(b + y) / 2 + 4}" fill="${on ? "var(--accent)" : "var(--muted)"}" stroke="var(--hero)" stroke-width="7" paint-order="stroke">${w}</text>`;
  });
  $("#network").innerHTML =
    `<g text-anchor="middle" style="font:600 12px var(--mono)">${lines}${labels}${points
      .map(([x, y], i) => {
        const end = i === 0 || i === 6,
          on = i !== 1 && i !== 4;
        return `<g transform="translate(${x} ${y})">${end ? '<circle r="24" fill="var(--accent)" opacity=".13"/>' : ""}<circle r="${end ? 16 : 13}" fill="${end ? "var(--accent)" : "var(--card)"}" stroke="${on ? "var(--accent)" : "var(--muted)"}" stroke-width="2"/><text y="4" fill="${end ? "white" : on ? "var(--accent)" : "var(--text)"}">${"S12345T"[i]}</text></g>`;
      })
      .join("")}</g>`;
}
network();

function favorite(x) {
  const yes = saved.has(x.id);
  return `<button class="fav ${yes ? "selected" : ""}" data-save="${x.id}" title="${yes ? "取消收藏" : "收藏"}" aria-pressed="${yes}">${icon("save", 18, yes)}</button>`;
}
const stages = [
  ["基础复盘", "先检查下标、边编号和不可达情况，限时手写一遍缩点与割点。"],
  [
    "2100 → 2400 · 熟练建模",
    "优先练树链剖分、网络流和离线连通性。合上题解后重写建图过程，并用小数据检查方案。",
  ],
  [
    "2400 → 2800 · 组合应用",
    "先写暴力，再分别练动态维护、图割与结构分解。对照极端树形和稠密图检查复杂度。",
  ],
  [
    "2800 → 3000 · 专题突破",
    "从可行解的交换条件出发，推导增广图或费用模型。完成后记录首次想到关键转化的时间。",
  ],
];
function outline() {
  const [intro, ...parts] = roadmap.split("\n## ");
  return `<details class="stage syllabus"><summary>完整分段清单 · 800 – 3500</summary><p>${esc(intro.split("\n")[2])}</p>${parts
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
  return [2, 3, 4, 1]
    .map((i) => {
      const a = xs.filter((x) => band(x) === i);
      const remaining = a.filter((x) => !done.has(x.id));
      if (pendingOnly && !remaining.length) return "";
      return !a.length
        ? ""
        : `<section class="stage"><h3>${stages[i - 1][0]} · ${a.filter((x) => done.has(x.id)).length}/${a.length}</h3><p>${stages[i - 1][1]}</p>${(pendingOnly ? remaining : a).map((x) => `<div class="row"><input type="checkbox" aria-label="掌握${x.title}" data-done="${x.id}" ${done.has(x.id) ? "checked" : ""}><div class="task"><a href="${urlFor(x)}">${x.title}</a><div class="exercises">${exercises(x)}</div></div>${badge(x)}${favorite(x)}</div>`).join("")}</section>`;
    })
    .join("");
}
function training(xs) {
  const count = xs.filter((x) => done.has(x.id)).length;
  return (
    `<section class="stage progress"><div><strong>已掌握 ${count} / ${xs.length}</strong><progress value="${count}" max="${xs.length}"></progress></div><button data-pending aria-pressed="${pendingOnly}">${pendingOnly ? "显示全部" : "只看未掌握"}</button></section>` +
    outline() +
    (road(xs) || '<div class="empty">当前筛选范围内的模板已全部掌握。</div>')
  );
}
const home = $("#browse"),
  reader = $("#reader");
const urlFor = (x) => "#map/" + (catalog.indexOf(x) + 1);
const fileName = (x) => x.id + ".hpp";
let current = null,
  backY = 0;
$("#rating").innerHTML = bands
  .map((name, i) => `<option value="${i}">${esc(name)}</option>`)
  .join("");
function listing(xs) {
  const buckets =
    tab === "templates" || input.value || $("#sort").value !== "default"
      ? [
          [
            tab === "templates"
              ? "模板库"
              : input.value
                ? "搜索结果"
                : groups[group],
            xs,
          ],
        ]
      : Object.keys(groups)
          .slice(1)
          .map((k) => [groups[k], xs.filter((x) => x.category === k)]);
  return buckets
    .filter(([, a]) => a.length)
    .map(
      ([title, a]) =>
        `<section class="bucket"><h2>${icon("core")} ${title} <small>${a.length}</small></h2><div class="panel">${a.map((x) => `<div class="entry"><a href="${urlFor(x)}">${done.has(x.id) ? icon("check", 15) : ""}${x.title}</a><code>${fileName(x)}</code><span class="complexity">${x.cost}</span>${badge(x)}${tab === "templates" ? `<button data-copy="${x.id}">${icon("copy", 15)}复制</button>` : favorite(x)}</div>`).join("")}</div></section>`,
    )
    .join("");
}
// Build once. Search metadata first and keep dependency-only matches below it.
const searchIndex = catalog.map((x) => {
  const text = [
    x.title, x.name, x.name.replaceAll("–", "-"), x.path, x.desc, x.idea, x.tip, x.note, x.example,
    x.api.entry, ...x.api.calls, x.api.inputs, x.api.outputs, x.api.reset,
    x.problem, x.problem.replaceAll("/", ""), x.solution?.title,
    groups[x.category], x.rating,
  ].join(" ").toLowerCase();
  const source = x.code.replace(/\/\*[\s\S]*?\*\/|\/\/[^\n]*/g, "");
  const symbols = new Set();
  const names = /\b(?:struct|class|using)\s+(\w+)|\b([A-Za-z_]\w*)\s*[(<]/g;
  for (const match of source.matchAll(names)) {
    symbols.add((match[1] || match[2]).toLowerCase());
  }
  return { x, text, symbols };
});
function matchingTemplates(query) {
  const terms = query.toLowerCase().split(/\s+|::/).filter(Boolean)
    .map((word) => word.replace(/\(\)$/, ""))
    .filter((word) => word && word !== "cp");
  const direct = [], related = [];
  for (const { x, text, symbols } of searchIndex) {
    if (tab === "saved" && !saved.has(x.id)) continue;
    if (terms.every((q) => text.includes(q))) direct.push(x);
    else if (terms.every((q) => text.includes(q) || symbols.has(q))) related.push(x);
  }
  return direct.concat(related);
}
function render() {
  document
    .querySelectorAll("nav a")
    .forEach((a) => a.classList.toggle("active", a.hash === "#" + tab));
  const pool = matchingTemplates(input.value);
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
  const xs = pool.filter((x) => byGroup(x) && byLevel(x));
  const cmp = {
    low: (a, b) => a.rating - b.rating,
    high: (a, b) => b.rating - a.rating,
    az: (a, b) => a.name.localeCompare(b.name),
  }[$("#sort").value];
  if (cmp) xs.sort(cmp);
  $("#cards").innerHTML = xs.length
    ? tab === "road"
      ? training(xs)
      : listing(xs)
    : `<section class="empty">${tab === "saved" && !saved.size ? "还没有收藏。点击模板右上角的书签即可保存。" : "没有匹配的模板，请调整筛选条件。"}<button data-reset>查看全部模板</button></section>`;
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
    `<div class="heading"><h2>使用指南</h2><button data-close title="关闭">×</button></div><div class="content"><h3>复制与提交</h3><p>将完整模板粘贴在 main 前，再把调用示例放进 main。使用 GNU C++23。模板已包含 <code>namespace cp</code>，直接使用 <code>cp::Graph</code> 等入口，无需再包一层命名空间。顶点默认从 0 开始，区间左闭右开。每份模板都含依赖，同一份公共依赖会自动去重。第三方代码保留来源和授权说明。</p><h3>多测复用</h3><p>详情页的多测一栏使用示例中的变量名和规模。reset 清除旧数据，记得换成下一组的规模再读入。普通最大流的 clear_flow 只清空流量，保留原图。</p><h3>Compro Snippet from File</h3><p>把 VS Code 扩展的 snippetDirectory 设为仓库中 snippets 的绝对路径，snippetExtensions 设为 ["hpp"]。重新打开编辑器后运行 Insert snippet。</p><h3>训练与搜索</h3><p>CF 评分为建议学习难度，并非官方题目评分。训练路线按阶段分组，勾选已掌握的算法。进度、主题和收藏只保存在当前浏览器。按 / 或 Ctrl / ⌘ + K 搜索，Esc 关闭详情。</p></div>`;
  if (!dialog.open) dialog.showModal();
  dialog.scrollTop = 0;
}
function verification(x) {
  const s = x.solution;
  if (!s) return "";
  const matrix = x.id === "quota_matching";
  const size = x.id === "kuhn_munkres" ? `两侧各 ${s.n} 点`
    : x.id === "weighted_bipartite_matching" ? `${s.n} 条边`
    : matrix || x.id === "planar_dual"
    ? `${s.n} × ${s.n} ${matrix ? "费用矩阵" : "网格"}`
    : (s.n >= 10000 ? s.n / 10000 + " 万" : s.n + " ") + "点";
  const [first, second] = {
    maxflow: ["长链", "双层并行路径"],
    vertex_cut: ["长链", "双层并行路径"],
    kuhn_munkres: ["负权单一方案", "稠密同列等权"],
    weighted_bipartite_matching: ["平行边", "星形重边"],
    quota_matching: ["对角线低价", "首列低价"],
    cactus: ["串联三角形", "共点三角形"],
    planar_dual: ["单位容量", "源端加倍"],
    edge_coloring: ["独立边", "星形"],
    replacement_paths: ["长链加直达边", "多条绕行路径"],
    k_shortest_walk: ["有向环", "等长并行路线"],
    dominator: ["长链", "多路汇合"],
  }[x.id] ?? ["长链", "星形"];
  const stat = (label, v) =>
    `<div><strong>${label}</strong>　${v.ms} ms · ${v.mib} MiB</div>`;
  return `<h2>实战验证</h2>
    <div class="note checks"><a target="_blank" rel="noopener" href="${s.url}">${esc(s.title)} ↗</a>
    <p>${s.tip}</p>
    <button data-mode="solution" data-reveal>查看实战题解 →</button>
    <p>接口检查通过 · ${s.trials} 组小图对拍 · ${size}压力测试</p>
    ${stat(first, s.chain)}${stat(second, s.star)}
    <details><summary>测试环境与范围</summary>
    <p>${esc(s.machine)} · C++23 -O2</p>
    <p>单次本地运行，耗时含进程启动和输入输出，内存为峰值 RSS。只验证所示题解与输入形状，未提交在线评测。</p>
    <a href="https://github.com/darrenhp/cp_graph/blob/main/tools/cases.py" target="_blank" rel="noopener">查看数据生成与判定方法 ↗</a></details></div>`;
}
function codePanel(x, mode) {
  const solution = mode === "solution";
  const options = [
    ["sample", "模板示例"],
    ["source", fileName(x)],
  ];
  if (x.solution) options.push(["solution", "实战题解"]);
  const text = solution
    ? x.solution.body
    : mode === "source"
      ? x.code
      : x.example;
  $("#snippet").innerHTML =
    `<div class="tabs">${options.map(([key, name]) => `<button data-mode="${key}" class="${mode === key ? "active" : ""}">${name}</button>`).join("")}</div>
    <pre tabindex="0">${highlight(text)}</pre>
    ${
      solution
        ? `<div class="actions"><button class="primary" data-solution="${x.id}">${icon("copy", 16)}复制完整题解</button><a href="${x.solution.url}" target="_blank" rel="noopener">${esc(x.solution.title)} ↗</a></div><small>仅展示调用代码，复制时自动在开头加入完整模板。</small>`
        : `
  <div class="actions"><button class="primary" data-copy="${x.id}">${icon("copy", 16)}复制完整模板</button><button data-run="${x.id}">复制可运行示例</button><button data-example="${x.id}">复制示例</button><button data-download="${x.id}">下载</button></div>
  <small>可运行示例包含全部依赖及 main，使用 C++23。断言通过时无输出。</small>`
    }`;
}
function mastery(x) {
  return `<button data-master aria-pressed="${done.has(x.id)}">${done.has(x.id) ? "✓ 已掌握" : "标记为已掌握"}</button>`;
}
// The example has only diagonal edges. Each can be selected independently.
function kmGuide(x) {
  return `<section class="km-guide">
    <h2>同一张图，三种选法</h2>
    <p>${esc(x.idea)}</p>
    <div class="km-demo">
      <div class="km-controls">
        <label>L1 — R1
          <select id="km-weight" aria-label="第二条边的权值">
            <option value="-5">负权 −5</option><option value="0">零权 0</option>
            <option value="4">正权 +4</option><option value="missing">删除这条边</option>
          </select>
        </label>
        <label><input type="checkbox" id="km-isolated"> 左右各加一个孤立点</label>
      </div>
      <div aria-live="polite" aria-atomic="true">
        <table aria-label="三种 KM 接口在当前图上的结果">
          <thead><tr><th>目标与接口</th><th>匹配数</th><th>总权</th></tr></thead>
          <tbody id="km-results"></tbody>
        </table>
        <p id="km-why"></p>
      </div>
    </div>
    <h2>三种模式如何处理边</h2>
    <dl class="km-rules">
      <dt><code>max_weight()</code> · 允许少选</dt>
      <dd>缺边、负权边和零权边在内部都按 0 分处理。求解后删掉这些配对，左右两侧都恢复为 <code>-1</code>。因此所有边都非正时返回空匹配，总权为 0。</dd>
      <dt><code>perfect()</code> · 必须配满较小侧</dt>
      <dd>只沿真实边增广，零权和负权都按原值参与。矩形图必须选满 <code>min(n, m)</code> 条边。无解返回 <code>std::nullopt</code>。旧接口 <code>work()</code> 与它相同。</dd>
      <dt><code>max_cardinality()</code> · 先比数量，再比总权</dt>
      <dd>缺边按 0 分补齐，每条真实边加同一笔奖励 <code>B = min(n, m) × 2⁶⁴</code>。每个匹配最多选 min(n, m) 条 long long 权值的边，非空图中任意两个匹配的总权差都小于 B，所以多选一条一定更优。条数相同时奖励抵消。返回时剔除补边，按原权计算总和。</dd>
    </dl>
    <h2>如何避免 bad_optional_access</h2>
    <p>直接调用 <code>add(u, v, w)</code>。若写成 <code>if (w &gt; 0)</code> 才加边，可能删掉配满所必需的边。这时 <code>work().value()</code> 会因结果为空而抛异常。下例假设题目要求无解输出 −1。</p>
    <pre><code>${highlight(`auto r = g.perfect();
if (!r) {
    std::cout << -1 << '\\n';
    return;
}
std::cout << r->weight << '\\n';`)}</code></pre>
    <p>另两种接口直接返回 <code>Result</code>，用 <code>r.weight</code> 取总权。若题目要求从 1 编号、未匹配输出 0，输出 <code>r.match_l[u] + 1</code> 即可。</p>
  </section>`;
}

function updateKmDemo() {
  const value = $("#km-weight").value;
  const missing = value === "missing";
  const w = missing ? 0 : Number(value);
  const isolated = $("#km-isolated").checked;
  const full = !missing && !isolated;
  const row = (goal, method, count, weight) =>
    `<tr><th scope="row">${goal}<code>${method}()</code></th><td>${count}</td><td>${weight}</td></tr>`;
  $("#km-results").innerHTML =
    row("总权最大", "max_weight", w > 0 ? 2 : 1, 10 + Math.max(0, w)) +
    row("配满较小侧", "perfect", full ? 2 : "无解", full ? 10 + w : "nullopt") +
    row("匹配数优先", "max_cardinality", missing ? 1 : 2, 10 + w);
  const reason = missing
    ? "删边后只剩一条真实边。补上的零分位置不会计入匹配数。"
    : w < 0
      ? "只求总权时选 10。优先匹配数时两条都选，总权为 10 − 5 = 5。"
      : w === 0
        ? "零权边也是真实边。多选它不改变总权，但匹配数从 1 变成 2。"
        : "两条边都能增加总权，且不争用端点，可以同时选。";
  const feasibility = isolated
    ? "两侧现在各有 3 个点，孤立点无法配对，perfect() 无解。"
    : missing
      ? "两侧各有 2 个点，perfect() 需要两条边，因此无解。"
      : "要配满两侧，就必须选这两条边。";
  $("#km-why").textContent = reason + feasibility;
}

function apiPanel(x) {
  const { entry, calls, inputs, outputs, reset } = x.api;
  const reuse = reset
    ? `<code>${esc(reset)};</code>`
    : [
          "extended_block_cut_trees",
          "directed_mst",
          "maximum_independent_set",
        ].includes(x.id)
      ? "换图时用新输入构造对象"
      : "用新输入再次调用";
  const source = x.path.replace("snippets/", "include/cp/");
  const deps = x.dependencies;
  const footprint = deps.length
    ? `<details class="deps"><summary>${x.lines} 行 · 已内联 ${deps.length} 个模块</summary>
      ${deps.map((p) => `<a target="_blank" rel="noopener" href="https://github.com/darrenhp/cp_graph/blob/main/include/cp/${p}">${esc(p)} ↗</a>`).join("")}</details>`
    : `${x.lines} 行 · 无本地依赖`;
  const sequence = x.id === "kuhn_munkres"
    ? "<code>cp::KM</code> → <code>add</code> → 按目标任选一种求解接口"
    : [entry, ...calls].map((name) => `<code>${esc(name)}</code>`).join(" → ");
  return `<div class="api">
    <div class="row"><strong>调用示例</strong><a target="_blank" rel="noopener" href="https://github.com/darrenhp/cp_graph/blob/main/${source}">模块源码 ↗</a></div>
    <div class="sequence">${sequence}</div>
    <dl><dt>输入</dt><dd>${esc(inputs)}</dd><dt>结果</dt><dd>${esc(outputs)}</dd><dt>多测</dt><dd data-reuse>${reuse}</dd><dt>模板</dt><dd data-footprint>${footprint}</dd></dl></div>`;
}
function show(x) {
  const section = catalog.filter((v) => v.category === x.category);
  const index = section.indexOf(x);
  const link = (item, prefix) =>
    item ? `<a href="${urlFor(item)}">${prefix} ${item.title}</a>` : "";
  const origin = [
    ["ei1333/library/", "ei1333/library · Unlicense"],
    ["tko919/library/", "tko919/library · CC0"],
    ["hitonanode/cplib-cpp", "hitonanode/cplib-cpp · MIT"],
  ].filter(([key]) => x.code.includes(key)).map(([, label]) => label).join(" · ") || "CP Graph";
  reader.innerHTML = `<div class="toc panel"><a class="back" href="#${tab}">← 返回${tab === "road" ? "训练题单" : tab === "saved" ? "我的收藏" : tab === "templates" ? "模板库" : "图论算法库"}</a><h3>${groups[x.category]}</h3><div>${section.map((v) => `<a class="${x === v ? "active" : ""}" href="${urlFor(v)}">${v.title}</a>`).join("")}</div></div>
  <article class="paper panel"><div class="crumb"><a href="#library">图论算法库</a>　/　${groups[x.category]}</div>
  <div class="row"><h1>${x.title}</h1>${favorite(x)}</div>
  <div class="meta">${badge(x)} <span>${x.cost}</span> <a class="file" target="_blank" rel="noopener" href="https://github.com/darrenhp/cp_graph/blob/main/${x.path}">${fileName(x)} ↗</a></div>
  <div class="actions">${mastery(x)}<button data-scroll="practice">相关练习 ↓</button><button data-scroll="snippet">代码示例 ↓</button><a href="https://oi-wiki.org/graph/" target="_blank" rel="noopener">OI Wiki ↗</a></div>
  <p class="note">${x.desc}</p>
  ${apiPanel(x)}
  ${x.id === "kuhn_munkres" ? kmGuide(x) : `<h2>思路与推导</h2><p>${x.idea}</p>`}
  <h2>适用条件与边界</h2><p>${x.note}</p>
  <h2>建模与实现</h2><p>${x.tip}</p>
  ${verification(x)}
  <hr><h2 id="practice">相关练习与拓展</h2><div class="exercises">${exercises(x, true)}</div>
  <div class="origin">${x.name} · ${origin}</div>
  <div class="row more">${link(section[index - 1], "←")}${link(section[index + 1], "下一篇 ·")}</div></article>
  <section class="panel" id="snippet"></section>`;
  if (x.id === "kuhn_munkres") updateKmDemo();
  codePanel(x, tab === "templates" ? "source" : "sample");
  document.title = x.title + " · CP Graph";
  const toc = $(".toc"),
    active = $(".toc .active");
  if (toc.scrollHeight > toc.clientHeight)
    toc.scrollTop = Math.max(0, active.offsetTop - toc.clientHeight / 2);
  $(".toc div").scrollLeft = Math.max(0, active.offsetLeft - 80);
}
function route() {
  const key = location.hash.slice(1) || "library";
  const x = /^map\/\d+$/.test(key)
    ? catalog[Number(key.slice(4)) - 1]
    : catalog.find((v) => v.id === key);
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
    return;
  }
  document.title = "CP Graph · 图论算法库";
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
  if ("close" in d) return closeDetail();
  if ("reset" in d) {
    group = "all";
    level = 0;
    input.value = "";
    location.hash = "library";
  }
  if (d.mode && current) {
    codePanel(current, d.mode);
    if ("reveal" in d) $("#snippet").scrollIntoView({ block: "nearest" });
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
    (x) => x.id === (d.example || d.copy || d.download || d.run || d.solution),
  );
  if (d.solution) return copy(x.code + "\n" + x.solution.body);
  if (d.run)
    return copy(
      x.code +
        "\nint main() {\n    " +
        x.example.replaceAll("\n", "\n    ") +
        "\n}\n",
    );
  if (d.copy || d.example) return copy(d.copy ? x.code : x.example);
  if (d.download) {
    const a = document.createElement("a");
    a.href = URL.createObjectURL(new Blob([x.code], { type: "text/plain" }));
    a.download = x.id + ".hpp";
    a.click();
    setTimeout(() => URL.revokeObjectURL(a.href), 1000);
    return;
  }
  render();
  document
    .querySelectorAll(".filters")
    .forEach((x, i) => (x.scrollLeft = filterScroll[i]));
});
document.onchange = (e) => {
  if (e.target === input) return;
  if (e.target.closest(".km-controls")) return updateKmDemo();
  if (e.target.id === "rating") level = Number(e.target.value);
  const id = e.target.dataset.solved;
  if (id) {
    e.target.checked ? solved.add(id) : solved.delete(id);
    write("solved", [...solved]);
    return;
  }
  const key = e.target.dataset.done;
  if (key) {
    e.target.checked ? done.add(key) : done.delete(key);
    write("done", [...done]);
  }
  render();
};
input.oninput = render;
document.onkeydown = (e) => {
  if (dialog.open) return;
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
      location.hash = "library";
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
