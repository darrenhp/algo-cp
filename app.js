const $ = (s) => document.querySelector(s);
const dialog = $("dialog"),
  input = $("input");
const tiers = [
  "≤ 1200",
  "1300 – 1600",
  "1700 – 2000",
  "2100 – 2400",
  "2500 – 2800",
  "2900+",
  "全部分档",
];
const colors = [
  "#929eaa",
  "#49ac74",
  "#25adaf",
  "#a16add",
  "#ee9c39",
  "#e86363",
  "#6a827a",
];
const paths = {
  moon: "M20 15A9 9 0 0 1 9 4a9 9 0 1 0 11 11Z",
  sun: "M12 2v2m0 16v2M2 12h2m16 0h2M5 5l2 2m10 10 2 2M5 19l2-2M17 7l2-2M17 12a5 5 0 1 1-10 0 5 5 0 1 1 10 0",
  search: "M17 10a7 7 0 1 1-14 0 7 7 0 1 1 14 0Zm-2 5 6 6",
  code: "m7 6-5 6 5 6m10-12 5 6-5 6m-3-15-4 18",
  arrow: "M6 18 18 6M7 6h11v11",
  clock: "M21 12a9 9 0 1 1-18 0 9 9 0 1 1 18 0M12 7v5l3 2",
  book: "M12 6Q8 3 2 5v14q6-2 10 1 4-3 10-1V5q-6-2-10 1v14",
  list: "M9 5h12M9 12h12M9 19h12M3 5h1M3 12h1M3 19h1",
  array: "M3 4h18v4H3zM3 11h13v4H3zM3 18h8v3H3z",
  tree: "M9 3h6v5H9zM3 16h6v5H3zm12 0h6v5h-6zM12 8v4m-6 4v-4h12v4",
  pal: "M12 3v18M8 6l-6 6 6 6m8-12 6 6-6 6",
  graph:
    "M8 6a2.5 2.5 0 1 1-5 0 2.5 2.5 0 1 1 5 0M21 12a2.5 2.5 0 1 1-5 0 2.5 2.5 0 1 1 5 0M8 18a2.5 2.5 0 1 1-5 0 2.5 2.5 0 1 1 5 0M5.5 9v6M8 7l8 4m0 2-8 4",
  check: "M4 12l5 5L20 6",
  copy: "M8 8h12v13H8zM4 16V3h12",
};
function icon(k, w = 18) {
  return `<svg width="${w}" height="${w}" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="${paths[k]}"/></svg>`;
}
const esc = (s) =>
  s.replaceAll("&", "&amp;").replaceAll("<", "&lt;").replaceAll(">", "&gt;");
const files = Object.keys(examples);
const ids = Object.keys(problems).sort(
  (a, b) => (problems[a][1] ?? Infinity) - (problems[b][1] ?? Infinity),
);
const tierOf = (k) => problems[k][1] == null ? 6 :
  [1200, 1600, 2000, 2400, 2800, Infinity].findIndex(
    (x) => problems[k][1] <= x,
  );
const done = new Set(JSON.parse(localStorage.getItem("learned") || "[]"));
const solved = new Set(JSON.parse(localStorage.getItem("solved") || "[]"));
const book = files.map((file) => topics.find((t) => t.file === file));
let page = "",
  tier = 3,
  graphState = 5;
function theme(dark) {
  document.documentElement.classList.toggle("dark", dark);
  $("#theme").innerHTML = icon(dark ? "sun" : "moon", 21);
  localStorage.setItem("theme", dark ? "dark" : "light");
}
theme(localStorage.getItem("theme") === "dark");
$("#theme").onclick = () =>
  theme(!document.documentElement.classList.contains("dark"));
$("#magnify").innerHTML = icon("search");
$("#stats").innerHTML = [
  ["book", topics.length, "个专题"],
  ["code", files.length, "份模板"],
  ["list", ids.length, "道练习"],
]
  .map(([i, n, t]) => `<span>${icon(i)}<b>${n}</b>${t}</span>`)
  .join("");
function graph(v) {
  graphState = v;
  const pi = [0, 0, 0, 1, 2, 3];
  let s = `<svg viewBox="0 0 540 194" aria-label="ababa 的 KMP 自动机"><defs><marker id="tip" markerWidth="7" markerHeight="7" refX="6" refY="3" orient="auto"><path d="M0 0 6 3 0 6" fill="#599b8c"/></marker></defs>`;
  for (let i = 1; i <= 5; i++) {
    const x = 35 + 94 * i,
      y = 35 + 94 * pi[i],
      sign = i % 2 ? -1 : 1;
    s += `<path d="M${x - 5} ${97 + sign * 22} C${x - 25} ${97 + sign * 101} ${y + 25} ${97 + sign * 101} ${y + 5} ${97 + sign * 24}" stroke="${v === i ? "#df8852" : "#71a99d"}" stroke-width="${v === i ? 2.5 : 1.5}" stroke-dasharray="5 5" fill="none" marker-end="url(#tip)"/>`;
  }
  for (let i = 0; i <= 5; i++) {
    const x = 35 + 94 * i;
    if (i < 5)
      s += `<path d="M${x + 22} 97h47" stroke="#599b8c" stroke-width="1.9" marker-end="url(#tip)"/><text x="${x + 46}" y="86" text-anchor="middle">${"ababa"[i]}</text>`;
    s += `<g data-node="${i}" class="${v === i ? "selected" : ""}"><circle cx="${x}" cy="97" r="21" fill="${v === i ? "#08836d" : i === pi[v] ? "var(--mint)" : "var(--paper)"}" stroke="${i === pi[v] && v ? "#df8852" : "#299682"}" stroke-width="2"/><text x="${x}" y="103" text-anchor="middle">${i}</text></g>`;
  }
  $("#graph").innerHTML =
    s +
    `</svg><button title="切换状态">KMP · fail[${v}] = ${pi[v]}　↻</button>`;
}
graph(5);
$("#graph").onclick = (e) =>
  graph(+(e.target.closest("g")?.dataset.node ?? (graphState + 5) % 6));
function problem(k) {
  const [name, rating, external] = problems[k];
  const url = external ?? "https://codeforces.com/problemset/problem/" + k.replace(/(\d+)([A-Z].*)/, "$1/$2");
  const link = page === "practice" && solutionTopics[k]
    ? `<a class="solutionLink" href="#dp/${solutionTopics[k]}">题解</a>` : "";
  return `<div class="row"><button data-solve="${k}" aria-label="标记 ${k} 完成" aria-pressed="${solved.has(k)}">${solved.has(k) ? "☑" : "☐"}</button><a target="_blank" rel="noopener" href="${url}">${k} · ${esc(name)} ↗</a>${link}<b style="color:${colors[tierOf(k)]}">${rating ?? "牛客"}</b></div>`;
}
const groups = [
  ["基础与构造", [0, 1, 2, 3, 4, 5, 12, 13]],
  ["前缀、匹配与周期", [6, 69, 7, 15, 48, 86, 92, 93, 82, 80, 81, 87, 16, 52, 20, 75, 30, 36, 39, 77]],
  ["哈希与位运算", [8, 26, 56, 27, 35]],
  ["字典树与 AC 自动机", [9, 49, 18, 24, 72, 55, 28, 88, 58, 59, 34, 38, 78, 50, 53]],
  ["序列与编辑距离", [10, 68, 64, 11, 43]],
  ["回文与划分", [14, 19, 23, 85, 70, 33, 90, 60, 61]],
  ["后缀数组与后缀树", [21, 54, 65, 66, 31, 37, 41, 67, 73, 74, 76, 45, 84]],
  ["后缀自动机", [22, 83, 71, 47, 25, 29, 32, 91, 57, 89, 62, 63, 40, 51]],
  ["组合与压缩", [17, 44, 46, 79, 42]],
];
const favorites = new Set(
  JSON.parse(localStorage.getItem("favorites") || "[]"),
);
let category = "all",
  current = null,
  listScroll = 0;
const titles = {
  map: "字符串算法库",
  dp: "字符串 DP",
  code: "C++ 模板库",
  practice: "字符串训练题单",
};
const favorite = (t) =>
  `<button class="star" data-fav="${t.id}" aria-label="收藏${t.title}" aria-pressed="${favorites.has(t.title)}"><svg width="18" height="20" viewBox="0 0 20 20" stroke="currentColor" fill="${favorites.has(t.title) ? "currentColor" : "none"}" stroke-width="1.6"><path d="M4 3q0-1 1-1h10q1 0 1 1v15l-6-4-6 4Z"/></svg></button>`;
function entry(t) {
  const dp = page === "dp";
  return `<div class="entry"><a class="entryTitle" href="#${page}/${t.id}">${t.title}${done.has(t.title) ? " ✓" : ""}${dp ? `<small>${esc(lessons[t.title].question)}</small>` : ""}</a>
 ${dp ? `<span class="kind">${dpTypes[t.id]}</span>` : `<span class="filename">${t.file ? `<a href="#${page}/${t.id}/source">${t.file}.hpp</a>` : "理论"}</span><span class="runtime">${t.time}</span>`}
 <span class="rating tier${t.tier}">${tiers[t.tier]}</span>${favorite(t)}</div>`;
}
function render() {
  const q = input.value
    .trim()
    .toLowerCase()
    .replace(/^cf(?=\d)/, "");
  const practice = page === "practice",
    code = page === "code",
    library = !practice && !code;
  const all = practice ? ids : code ? book : topics;
  const level = (t) => (practice ? tierOf(t) : t.tier);
  const filtered = all.filter((t) => {
    const keys = practice
      ? [
          solutionTopics[t] ? "题解 完整程序" : "",
          t,
          ...problems[t], problems[t][2] ? "牛客" : "",
          ...topics
            .filter((x) => x.problems.includes(t))
            .map((x) => x.title + x.alias),
        ]
      : [
          t.title,
          t.problems.some(k => solutionTopics[k] === t.id) ? "题解 完整程序" : "",
          t.alias,
          t.file,
          topicGuide[guideKey(t)]?.flat().join(" "),
          apiCosts[guideKey(t)]?.flat().join(" "),
          t.summary,
          dpTypes[t.id],
          [48, 80, 81, 82, 86, 92, 93].includes(t.id) ? "board 树 boarder树 border树" : "",
          ...applications[t.id].flatMap(([q, a]) => [q, a]),
          ...t.problems,
          ...Object.values(lessons[t.title]),
          dpExamples[t.title],
          examples[t.file],
        ];
    return (
      (tier === 6 || level(t) === tier) &&
      keys.join(" ").toLowerCase().includes(q)
    );
  });
  const count = practice ? solved.size : done.size,
    total = practice ? ids.length : topics.length;
  $("#ratio").textContent = count + " / " + total;
  $("progress").max = total;
  $("progress").value = count;
  $("#rating").hidden = !library;
  $("#rating").value = tier;
  const catBtn = (key, name, n) =>
    `<button data-cat="${key}" class="${key === category ? "active" : ""}">${name}<small>${n}</small></button>`;
  $("#tiers").innerHTML = library
    ? catBtn("all", "全部专题", filtered.length) +
      catBtn(
        "fav",
        "我的收藏",
        filtered.filter((t) => favorites.has(t.title)).length,
      ) +
      '<div class="sectionLabel">知识分类</div>' +
      groups
        .map(([name, keys], i) =>
          catBtn(
            String(i),
            name,
            keys.filter((id) => filtered.includes(topics[id])).length,
          ),
        )
        .join("")
    : [6, 0, 1, 2, 3, 4, 5]
        .map(
          (i) =>
            `<button data-tier="${i}" class="${tier === i ? "active" : ""}"><i style="--color:${colors[i]}"></i>${tiers[i]}<small>${i === 6 ? all.length : all.filter((t) => level(t) === i).length}</small></button>`,
        )
        .join("");
  $("#info").innerHTML = practice
    ? 'CF 按题目评分分档，牛客题收录在全部分档。进度仅保存在当前浏览器。<button class="route-link" data-road>2100 → 3000 训练路线 ↗</button>　<button class="route-link" data-solutions>查看完整题解</button>'
    : code
      ? 'C++23 · <a href="https://github.com/darrenhp/cp_string/tree/main/snippets">snippets/ ↗</a>　<button class="route-link" data-builder="sam_core">组合模板</button>　<button class="route-link" data-config>配置 Compro Snippet</button>'
      : page === "dp"
        ? '<details class="guide" open><summary>先确定依赖方向，再选转移顺序</summary><p>沿树边聚合子树信息，用子节点在前的顺序。继承祖先信息时反过来。SAM 字符边严格增加长度，可以逆拓扑计算；AC 和 KMP 的补全转移会成环，需要再加已读长度这一维。</p><p>计数从空方案 1 开始，不可达为 0。求最大值时不可达设为 −∞，最小值则用 +∞。先判断可达再加代价。下方难度沿用所属专题的学习分档。</p></details>'
        : "";
  $("#list").innerHTML =
    (library
      ? groups
          .map(([name, keys], i) => {
            if (!["all", "fav", String(i)].includes(category)) return "";
            const items = keys
              .map((id) => topics[id])
              .filter(
                (t) =>
                  filtered.includes(t) &&
                  (category !== "fav" || favorites.has(t.title)),
              );
            return items.length
              ? `<section class="group"><h2>${icon(["array", "graph", "code", "tree", "list", "pal", "tree", "graph", "book"][i], 21)}${name}<small>${items.length}</small></h2><div class="entries">${items.map(entry).join("")}</div></section>`
              : "";
          })
          .join("")
      : filtered
          .map((t) =>
            practice
              ? problem(t)
              : `<div class="row"><a href="#code/${t.id}/source"><b>${t.file}.hpp</b><br><small>${t.title} · ${t.time}</small></a><button data-copy="${t.file}">${icon("copy")} 复制</button></div>`,
          )
          .join("")) ||
    '<div class="row">暂无匹配项<button data-tier="6">重置筛选</button></div>';
}
$("#rating").innerHTML = [6, 0, 1, 2, 3, 4, 5]
  .map(
    (i) => `<option value="${i}">${i === 6 ? "全部难度" : tiers[i]}</option>`,
  )
  .join("");
$("#rating").onchange = (e) => {
  tier = +e.target.value;
  render();
};
const cache = {};
function source(file) {
  if (!cache[file])
    cache[file] = fetch(partPath(file) + "?v=22")
      .then((r) => {
        if (!r.ok) throw Error();
        return r.text();
      })
      .catch((e) => {
        delete cache[file];
        throw e;
      });
  return cache[file];
}
function show(crumb, html) {
  $("#crumb").textContent = crumb;
  $("dialog article").innerHTML = html;
  if (!dialog.open) dialog.showModal();
  dialog.scrollTop = 0;
}
const runnable = (t) => program(t, source);
// 展示层只给受控的 C++ 词法片段着色；复制始终使用未修改的源码。
function highlightCpp(code) {
  const tokens =
    /(\/\/[^\n]*)|("(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')|\b(auto|bool|char|class|const|constexpr|else|explicit|for|if|int|long|namespace|private|public|requires|return|static|struct|template|typename|using|void|while)\b|\b\d+\b/g;
  let html = "",
    start = 0;
  for (const m of code.matchAll(tokens)) {
    const type = m[1]
      ? "comment"
      : m[2]
        ? "string"
        : m[3]
          ? "keyword"
          : "number";
    html +=
      esc(code.slice(start, m.index)) +
      `<span class="cpp-${type}">${esc(m[0])}</span>`;
    start = m.index + m[0].length;
  }
  return html + esc(code.slice(start));
}
function borderTrace(step) {
  const parent = [0, 0, 0, 1, 2, 3],
    f = parent.map(() => 1);
  const coords = [
    [45, 86],
    [150, 42],
    [150, 130],
    [255, 42],
    [255, 130],
    [360, 42],
  ];
  let from, to;
  for (let i = 5; i > 5 - step; --i) {
    from = i;
    to = parent[i];
    f[to] += f[i];
  }
  const edges = coords
    .map(([x, y], i) => {
      if (i === 0) return "";
      const [px, py] = coords[parent[i]];
      return `<line x1="${x}" x2="${px}" y1="${y}" y2="${py}" stroke="${i === from ? "#dc8f4e" : "#80b7aa"}" stroke-width="${i === from ? 4 : 2}"/>`;
    })
    .join("");
  const nodes = coords
    .map(
      ([x, y], i) =>
        `<g transform="translate(${x} ${y})"><circle r="21" fill="${i === from ? "#ba6226" : i === to ? "#087c68" : "var(--paper)"}" stroke="var(--accent)"/><text y="5" fill="${i === from || i === to ? "white" : "var(--ink)"}">${i}</text><text y="39" fill="var(--sub)">f=${f[i]}</text></g>`,
    )
    .join("");
  return `<div class="trace"><strong>ababa · 从长前缀向上汇总</strong>
 <svg viewBox="0 0 410 185" role="img" aria-label="Border 树，节点表示前缀长度，当前计数 ${f.join("、")}">${edges}${nodes}</svg>
 <output aria-live="polite">${step ? `f[${to}] += f[${from}]　→　f[${to}] = ${f[to]}` : "初始时，每个前缀在自身末尾出现一次。"}</output>
 <div class="options"><button class="pill" data-step="${step - 1}" ${step ? "" : "disabled"}>上一步</button><span>${step} / 5</span><button class="primary" data-step="${(step + 1) % 6}">${step === 5 ? "重新演示" : "下一步"}</button></div></div>`;
}

function applicationGuide(id) {
  const rows = applications[id].map(([q, text, target]) =>
    `<h4>${esc(q)}</h4><p>${esc(text)}${target == null ? "" : ` <a href="#dp/${target}">${topics[target].title} →</a>`}</p>`);
  return `<section class="apiGuide" id="applications"><h3>经典应用与特殊性质</h3>${rows.join("")}</section>`;
}

function guideKey(t) {
  if (t.id === 92 || t.id === 93) return "border_queries";
  return t.id === 88 ? "aho_corasick" : t.file;
}

function costGuide(key) {
  const rows = apiCosts[key];
  if (!rows) return "";
  const body = rows.map(([api, cost]) =>
    `<div><dt>${esc(api)}</dt><dd>${esc(cost)}</dd></div>`).join("");
  const cached = ["border_tree", "suffix_array", "sam", "eertree", "aho_corasick", "sparse_ac", "rollback_sam", "fail_index"].includes(key);
  const test = key === "border_queries" ? "border_queries.cpp" : cached ? "api_cache.cpp" : "examples.js";
  const label = key === "border_queries" ? "查看穷举对拍" : cached ? "查看接口回归测试" : "查看示例测试";
  return `<section class="apiCosts"><h3>查询成本与使用边界</h3><dl>${body}</dl><small>GNU C++23 示例已在本地编译运行 · <a href="https://github.com/darrenhp/cp_string/blob/main/tests/${test}" target="_blank" rel="noopener">${label} ↗</a></small></section>`;
}

function apiGuide(file) {
  const rows = topicGuide[file];
  if (!rows) return "";
  return `<section class="apiGuide" id="api"><h3>接口速查</h3>${rows.map(([q, a]) => `<h4>${esc(q)}</h4><p>${esc(a)}</p>`).join("")}</section>`;
}

function detail(t, mode) {
  const { title, file, id } = t;
  const lesson = lessons[title],
    demo = dpExamples[title];
  const extra = dependency(t);
  const paper = id === 76 ? "1601.08051" : id === 70 ? "2210.02292" : [73, 74].includes(id) ? "1311.6235" : "";
  const ref = id === 88 ? "ac-automaton" : {
    suffix_tree: "sa",
    suffix_array: "sa",
    sam: "sam",
    sam_lct_hook: "sam",
    eertree: "pam",
    aho_corasick: "ac-automaton",
    border_tree: "kmp",
    kmp: "kmp",
    kmp_dfa: "kmp",
    z_function: "z-func",
    trie: "trie",
    manacher: "manacher",
    rolling_hash: "hash",
    xor_trie: "trie",
    lyndon: "lyndon",
    lyndon_tree: "lyndon",
    suffix_stats: "sa",
    substring_index: "sa",
    wavelet_matrix: "sa",
    bidirectional_lce: "sa",
    fail_index: "ac-automaton",
    sparse_ac: "ac-automaton",
    online_ac: "ac-automaton",
    rollback_sam: "sam",
    document_index: "sam",
    range_successor: "sam",
    rollback_kmp: "kmp",
    deque_eertree: "pam",
    paired_palindrome: "pam",
  }[file];
  const key = t.problems.find(k => solutionTopics[k] === id);
  const label = key && (key.startsWith("NC") ? "牛客 " : "CF ") + key;
  const related = id === 48
    ? '<div class="options"><a class="pill" href="#dp/82">CF 126B · 第三次出现 →</a><a class="pill" href="#dp/80">牛客 · 字符串拓印 →</a><a class="pill" href="#dp/81">牛客 · 星纹共鸣 →</a></div>'
    : "";
  const solution = key ? `<section id="solution"><h3>${label} · ${esc(problems[key][0])}</h3>
    <p>完整程序包含模板和输入输出，可直接用 GNU C++23 编译。已做本地测试，未提交在线评测。</p>
    <div class="options"><button class="primary" data-solution="${solutionFile(key)}">复制 ${label} 完整程序</button>
    <a class="pill" href="https://github.com/darrenhp/cp_string/blob/main/verify/${solutionFile(key)}.cpp" target="_blank" rel="noopener">查看输入输出代码 ↗</a></div></section>` : "";
  const siblings = groups.find(([, keys]) => keys.includes(id));
  const intro = `<section id="principle"><h3>思路与推导</h3><p>${esc(t.idea)}</p>${id === 54 ? saisGuide() : id === 21 ? '<p><a href="#map/54">继续阅读 SA-IS 线性构造与分步演示 →</a></p>' : ""}<h3>适用条件与边界</h3><p>${esc(t.note)}</p></section>`;
  const dp = `<section id="method"><h3>如何做 DP · ${dpTypes[id]}</h3><p class="callout">${esc(lesson.question)}</p><h4>01　状态与初始化</h4><p>${esc(lesson.state)}</p><h4>02　转移</h4><div class="formula">${esc(lesson.transition)}</div>${id === 48 ? borderTrace(0) : id === 63 ? chainTrace() : classicTrace(id)}<h4>03　顺序、答案与复杂度</h4><p class="dpCost">本例时间　${esc(dpCosts[id])}</p><p>${esc(lesson.order)}</p><h4>04　手算与易错点</h4><p>${esc(lesson.example)}</p></section>`;
  const tools = `<button class="primary" data-run="${id}">${icon("copy", 16)} 复制可运行示例</button><button class="pill" data-builder="topic">组合模板</button><button class="pill" data-copy="${file}">复制头文件</button><a class="pill" id="download" href="snippets/${file}.hpp" download>下载</a>`;
  const side = `<section class="codePanel"><div class="codeNav"><button data-tab="demo">DP 示例</button><button data-tab="usage">基础用法</button><button data-tab="source" data-file="${file}">${file}.hpp</button>${extra ? `<button data-tab="dep" data-file="${extra}">${extra}.hpp</button>` : ""}</div>
 <pre id="demo">${highlightCpp(demo)}</pre><pre id="usage">${highlightCpp(examples[file])}</pre><pre id="source">加载中…</pre>${extra ? '<pre id="dep">加载中…</pre>' : ""}<div class="options">${tools}</div>
 <small>${extra ? `DP 示例依赖 ${file}.hpp 和 ${extra}.hpp，可分别切换查看。 ` : ""}可运行示例含全部依赖，使用 GNU C++23。断言通过时无输出。</small></section>`;
  $("#reader").className = file ? "" : "theory";
  $("#reader").innerHTML =
    `<div class="toc"><a class="back" href="#${page}">← 返回${titles[page]}</a><div class="sectionLabel">${siblings[0]}</div>${siblings[1].map((k) => `<a class="${id === k ? "active" : ""}" href="#${page}/${k}">${topics[k].title}</a>`).join("")}</div>
 <article class="paper"><div class="crumb"><a href="#${page}">${titles[page]}</a>　/　${siblings[0]}</div>
 <div class="articleTitle"><h2>${title}</h2>${favorite(t)}</div>
 <div class="tags"><span class="rating tier${t.tier}">${tiers[t.tier]}</span><span>基础算法 · ${t.time}</span>${file ? `<button data-tab="source">${file}.hpp ↗</button>` : ""}</div>
 <div class="options"><button class="pill" data-done="${id}">${done.has(title) ? "✓ 已掌握" : "标记为已掌握"}</button><button class="pill" data-jump="method">DP 推导 ↓</button><button class="pill" data-jump="applications">经典应用 ↓</button>${id === 88 || id === 89 ? '<a href="https://oi-wiki.org/graph/virtual-tree/" target="_blank" rel="noopener">OI Wiki · 虚树 ↗</a>' : ""}${paper ? `<a href="https://arxiv.org/abs/${paper}" target="_blank" rel="noopener">参考论文 ↗</a>` : ""}<button class="pill" data-jump="api">接口速查 ↓</button>${key ? '<button class="pill" data-jump="solution">完整程序 ↓</button>' : ""}${file ? '<button class="pill" data-tab="demo">代码示例 ↓</button>' : ""}${ref ? `<a href="https://oi-wiki.org/string/${ref}/" target="_blank" rel="noopener">OI Wiki ↗</a>` : ""}</div>
 <p class="callout">${esc(t.summary)}</p>${costGuide(guideKey(t))}${related}${page === "dp" ? dp + intro : intro + dp}
 ${applicationGuide(id)}${apiGuide(guideKey(t))}${solution}<h3>相关练习与拓展</h3>${t.problems.map(problem).join("")}</article>${side}`;
  if (classicCases[id]) setupClassic(id, $(".classicTrace"));
  if (id === 63) setupChain($(".chainTrace"));
  for (const [key, name] of [
    ["source", file],
    ["dep", extra],
  ]) {
    if (!name) continue;
    const block = $("#" + key);
    source(name)
      .then((x) => (block.innerHTML = highlightCpp(x)))
      .catch(() => (block.textContent = "加载失败，请刷新重试。"));
  }
  setTab(mode === "source" ? "source" : "demo", mode === "source");
}
function setTab(tab, jump) {
  const panel = $(".codePanel");
  for (const block of panel.querySelectorAll("pre"))
    block.hidden = block.id !== tab;
  const name = panel.querySelector(
    '[data-tab="' + (tab === "dep" ? "dep" : "source") + '"]',
  ).dataset.file;
  panel.querySelector("[data-run]").dataset.usage = tab === "usage" ? "1" : "0";
  panel.querySelector("[data-copy]").dataset.copy = name;
  $("#download").href = partPath(name);
  panel.scrollTop = 0;
  document
    .querySelectorAll(".codeNav button")
    .forEach((b) => b.classList.toggle("active", b.dataset.tab === tab));
  if (jump && matchMedia("(max-width: 1399px)").matches)
    $(".codePanel").scrollIntoView();
}
function route() {
  let [p, id, mode] = location.hash.slice(1).split("/");
  if (!Object.hasOwn(titles, p)) p = "map";
  const previous = current,
    changed = p !== page;
  if (changed) {
    page = p;
    tier = 6;
    category = "all";
    input.value = "";
    listScroll = 0;
  }
  current = /^\d+$/.test(id) && topics[id] ? topics[id] : null;
  if (!previous && current && !changed) listScroll = window.scrollY;
  document
    .querySelectorAll("nav a")
    .forEach((a) => a.classList.toggle("on", a.hash === "#" + page));
  $("h1").textContent = titles[page];
  document.title = (current?.title || titles[page]) + " · CP String";
  $("#tagline").textContent = {
    map: "面向算法竞赛的字符串讲解、DP 推导与 C++23 模板",
    dp: "从状态设计到转移实现，按结构学习动态规划。",
    code: "独立头文件、调用示例与可直接复制的竞赛代码。",
    practice: "从 2100 走向 3000，按题型或题号选择下一场练习。",
  }[page];
  document.body.classList.toggle("reading", !!current);
  dialog.close();
  window.scrollTo(0, 0);
  if (current) detail(current, mode);
  else {
    $("#reader").innerHTML = "";
    render();
    if (previous && !changed) window.scrollTo(0, listScroll);
  }
}
function closeDialog() {
  dialog.close();
}
$("#close").onclick = closeDialog;
dialog.oncancel = closeDialog;
dialog.onclick = (e) => {
  if (e.target === dialog) closeDialog();
};
window.onhashchange = route;
input.oninput = render;
document.onkeydown = (e) => {
  if (e.key === "Escape" && current && !dialog.open) location.hash = page;
  if (
    !current &&
    e.key === "/" &&
    !dialog.open &&
    document.activeElement !== input
  ) {
    e.preventDefault();
    input.focus();
  }
};
let timer;
document.addEventListener("click", async (e) => {
  const b = e.target.closest("button");
  if (!b) {
    const row = e.target.closest(".entry");
    if (row && !e.target.closest("a")) row.querySelector(".entryTitle").click();
    return;
  }
  const d = b.dataset;
  if (d.builder) {
    const parts = d.builder === "topic" ? exampleParts(current, $(".codePanel [data-run]").dataset.usage === "1") : [d.builder];
    openBuilder(parts);
    return;
  }
  if (d.sais || d.wordChoice) {
    const box = b.closest(".saisTrace");
    const word = d.wordChoice || box.dataset.word;
    box.outerHTML = saisTrace(word, Number(d.sais || 0));
    $(".saisTrace .primary").focus({ preventScroll: true });
  }
  if (d.step) {
    const trace = b.closest(".trace");
    trace.outerHTML = borderTrace(+d.step);
    $(".trace .primary").focus({ preventScroll: true });
  }
  if ("solutions" in d) {
    tier = 6;
    input.value = "题解";
    render();
  }
  if (d.cat) {
    category = d.cat;
    render();
    $(".layout").scrollIntoView({ block: "start" });
  }
  if (d.fav) {
    const title = topics[d.fav].title;
    if (favorites.has(title)) favorites.delete(title);
    else favorites.add(title);
    localStorage.setItem("favorites", JSON.stringify([...favorites]));
    if (current) b.outerHTML = favorite(current);
    else render();
  }
  if (d.tab) setTab(d.tab, true);
  if (d.jump) $("#" + d.jump).scrollIntoView();
  if (d.tier) {
    tier = +d.tier;
    category = "all";
    input.value = "";
    render();
  }
  if (d.done || d.solve) {
    const set = d.done ? done : solved,
      key = d.done ? topics[d.done].title : d.solve;
    if (set.has(key)) set.delete(key);
    else set.add(key);
    localStorage.setItem(
      d.done ? "learned" : "solved",
      JSON.stringify([...set]),
    );
    render();
    if (d.done) b.textContent = set.has(key) ? "✓ 已掌握" : "标记为已掌握";
    else if (dialog.open || current) b.parentElement.outerHTML = problem(key);
  }
  if (d.copy || d.run || d.solution || d.bundleCopy) {
    let code = "";
    try {
      if (d.bundleCopy) code = $("#bundlePreview").textContent;
      else if (d.solution) {
        const response = await fetch("verify/" + d.solution + ".cpp?v=22");
        if (!response.ok) throw Error("读取评测程序失败");
        code = await standaloneSolution(await response.text(), source);
      } else if (d.run) code = await program(topics[d.run], source, d.usage === "1");
      else code = await source(d.copy);
      await navigator.clipboard.writeText(code);
      $("#notice").textContent = d.bundleCopy ? "已复制组合模板" : d.solution ? "已复制完整程序（含输入输出）" : d.run
        ? "已复制可运行示例"
        : "已复制 " + d.copy + ".hpp";
    } catch {
      show("手动复制", "<pre></pre>");
      $("dialog article pre").textContent = code || "文件读取失败，请重试。";
    }
    (dialog.open ? dialog : document.body).append($("#notice"));
    clearTimeout(timer);
    timer = setTimeout(() => ($("#notice").textContent = ""), 1800);
  }
  if ("road" in d) {
    const steps = [
      [
        "01 · 对比后缀结构",
        "用 SA 和 SAM 各做一次 427D。接着分别实现按出现次数和按不同子串的字典序查询。",
        ["427D", "128B", "873F"],
      ],
      [
        "02 · 动静转换",
        "从静态自动机出发，练习二进制分组、版本树回溯和失配树上的子树加。",
        ["710F", "1207G", "163E"],
      ],
      [
        "03 · 追踪状态与周期",
        "手算一次 SAM 中沿后缀链接缩短匹配长度的过程。再尝试用等差链优化回文划分。",
        ["235C", "932G", "914F"],
      ],
      [
        "04 · 综合训练",
        "把区间限制翻译成结束位置约束，再挑战子串定位、树上合并和回文 DP。",
        ["666E", "1037H", "700E", "906E", "1043G"],
      ],
    ];
    show(
      "建议顺序 · 题分不等于知识点难度",
      "<h2>2100 → 3000 训练路线</h2>" +
        steps
          .map(
            ([head, text, ks]) =>
              "<h3>" +
              head +
              "</h3><p>" +
              text +
              "</p>" +
              ks.map(problem).join(""),
          )
          .join(""),
    );
  }
  if ("config" in d)
    show(
      "VS Code",
      `<h2>Compro Snippet from File</h2><p>克隆仓库，将下方目录改成本机 snippets 的绝对路径，写入工作区 settings.json 后重载窗口。用命令面板的 Insert snippet 选择文件。</p><pre>{
  "compro-snippet-from-file.snippetDirectory": "/path/to/cp_string/snippets",
  "compro-snippet-from-file.snippetExtensions": ["hpp"]
}</pre><p>用 g++ -std=c++23 编译。部分模板需要标准库支持 views::zip、views::chunk_by 和 ranges::to。默认使用 0 下标和左闭右开区间。稠密字母表默认为小写英文字母。示例若标注两个头文件，请同时插入。也可以点击「组合模板」自动展开依赖。</p><p>按需生成适合直接插入的独立文件目录，可在仓库根目录运行以下命令，再把上面的路径指向新目录。</p><pre>node tools/bundle.js --dir ./bundles --compact</pre>`,
    );
});
route();
