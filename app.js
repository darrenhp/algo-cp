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
const names = [
  "字符串基本功",
  "入门算法",
  "核心工具",
  "核心数据结构",
  "进阶组合",
  "专题拓展",
  "全部专题",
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
  (a, b) => problems[a][1] - problems[b][1],
);
const tierOf = (k) =>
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
  const [name, rating] = problems[k];
  return `<div class="row"><button data-solve="${k}" aria-label="标记 ${k} 完成" aria-pressed="${solved.has(k)}">${solved.has(k) ? "☑" : "☐"}</button><a target="_blank" rel="noopener" href="https://codeforces.com/problemset/problem/${k.replace(/(\d+)([A-Z].*)/, "$1/$2")}">${k} · ${esc(name)} ↗</a><b style="color:${colors[tierOf(k)]}">${rating}</b></div>`;
}
function card(t, index) {
  const { title, alias, summary, file, id, time } = t;
  return `<div class="card" data-open="${id}"><div class="cardtitle"><div class="symbol">${icon(["array", "tree", "pal", "graph"][index % 4], 25)}</div><div><a href="#${page}/${id}"><strong>${title}${done.has(title) ? " ✓" : ""}</strong></a><small>${alias}</small></div><div class="arrow">${icon("arrow")}</div></div><p>${summary}</p><div class="meta"><span>${icon("clock", 15)}${time}</span>${file ? `<button data-code="${id}">${icon("code", 16)} C++ 模板</button>` : "<span>理论专题</span>"}</div></div>`;
}
function render() {
  const q = input.value
    .trim()
    .toLowerCase()
    .replace(/^cf(?=\d)/, "");
  const practice = page === "practice",
    code = page === "code";
  const all = practice ? ids : code ? book : topics;
  const level = (t) => (practice ? tierOf(t) : t.tier);
  const filtered = all.filter((t) =>
    q
      ? (practice
          ? [
              t,
              ...problems[t],
              ...topics
                .filter((x) => x.problems.includes(t))
                .map((x) => x.title + x.alias),
            ]
          : [t.title, t.alias, t.file, t.summary, ...t.problems]
        )
          .join(" ")
          .toLowerCase()
          .includes(q)
      : tier === 6 || level(t) === tier,
  );
  $("#tiers").innerHTML = [6, 0, 1, 2, 3, 4, 5]
    .map(
      (i) =>
        `<button data-tier="${i}" class="${!q && tier === i ? "active" : ""}"><i style="--color:${colors[i]}"></i>${tiers[i]}<small>${i === 6 ? all.length : all.filter((t) => level(t) === i).length}</small></button>`,
    )
    .join("");
  const n = practice ? solved.size : done.size,
    m = practice ? ids.length : topics.length;
  $("#ratio").textContent = n + " / " + m;
  $("progress").max = m;
  $("progress").value = n;
  $("#heading").innerHTML =
    (q
      ? "搜索结果"
      : tier === 6
        ? ["全部专题", "全部模板", "全部练习"][
            ["map", "code", "practice"].indexOf(page)
          ]
        : tiers[tier]) +
    `<small>${q || tier === 6 || page !== "map" ? filtered.length + (practice ? " 道题" : code ? " 份模板" : " 个专题") : names[tier]}</small>`;
  $("#info").innerHTML = practice
    ? '按题目实际评分分档，勾选记录保存在当前浏览器。<button class="route-link" data-road>2100 → 3000 训练路线 ↗</button>'
    : code
      ? 'C++17 · <a href="https://github.com/darrenhp/cp_string/tree/main/snippets">snippets/ ↗</a>　<button style="display:inline" data-config>配置 Compro Snippet</button>'
      : "";
  $("#list").innerHTML =
    filtered
      .map((t, i) =>
        practice
          ? problem(t)
          : code
            ? `<div class="row"><a href="#code/${t.id}/source"><b>${t.file}.hpp</b><br><small>${t.title} · ${t.time}</small></a><button data-copy="${t.file}">${icon("copy")} 复制</button></div>`
            : card(t, i),
      )
      .join("") ||
    '<div class="row">没有匹配项，试试其他关键词。<button data-tier="6">显示全部</button></div>';
}
const cache = {};
function source(file) {
  if (!cache[file])
    cache[file] = fetch("snippets/" + file + ".hpp?v=2")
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
  $("article").innerHTML = html;
  if (!dialog.open) dialog.showModal();
  dialog.scrollTop = 0;
}
async function detail(t, code) {
  const { title, summary, idea, note, file, id } = t;
  const base = `<h2>${title}</h2><p>${t.alias} · ${t.time}</p>`;
  const btn = `<button class="primary" data-done="${id}">${done.has(title) ? "✓ 已掌握" : "标记为已掌握"}</button>`;
  const link = file
    ? `<a class="pill" href="#${page}/${id}/source">查看 ${file}.hpp</a>`
    : "";
  const ref = {
    suffix_array: "sa",
    sam: "sam",
    sam_lct_hook: "sam",
    eertree: "pam",
    aho_corasick: "ac-automaton",
    kmp: "kmp",
    kmp_dfa: "kmp",
    z_function: "z-func",
    trie: "trie",
    manacher: "manacher",
    rolling_hash: "hash",
  }[file];
  const more = ref
    ? `<a href="https://oi-wiki.org/string/${ref}/" target="_blank" rel="noopener">OI Wiki ↗</a>`
    : "";
  const sample = file
    ? `<h3>调用示例 · ${file}.hpp</h3><pre>${esc(examples[file])}</pre>`
    : "";
  if (code && file) {
    show(
      file + ".hpp",
      base +
        `<div class="options"><button class="primary" data-copy="${file}">复制头文件</button><a class="pill" href="snippets/${file}.hpp" download>下载</a><a href="#${page}/${id}">返回讲解</a></div>` +
        sample +
        '<h3>完整实现</h3><pre id="source">加载中…</pre>',
    );
    const block = $("#source");
    try {
      block.textContent = await source(file);
    } catch {
      block.textContent = "读取失败，请通过 HTTP 打开网站或重试。";
    }
  } else
    show(
      tiers[t.tier] + " · " + names[t.tier],
      base +
        `<div class="options">${btn}${link}${more}</div><p>${summary}</p><h3>核心思路</h3><p>${idea}</p><h3>推导与边界</h3><p>${note}</p>${sample}<h3>相关练习与拓展</h3>${t.problems.map(problem).join("")}`,
    );
}
function route() {
  let [p, id, mode] = location.hash.slice(1).split("/");
  if (!["map", "code", "practice"].includes(p)) p = "map";
  if (p !== page) {
    page = p;
    tier = p === "map" ? 3 : 6;
    input.value = "";
    window.scrollTo(0, 0);
  }
  document
    .querySelectorAll("nav a")
    .forEach((a) => a.classList.toggle("on", a.hash === "#" + page));
  $("h1").textContent = {
    map: "字符串算法图谱",
    code: "C++ 模板库",
    practice: "字符串训练题单",
  }[page];
  $("#tagline").textContent = {
    map: "按 Codeforces 难度分档，从字符串基础到高阶专题。",
    code: "独立头文件、调用示例与可直接复制的竞赛代码。",
    practice: "从 2100 走向 3000，按实际题分选择下一场练习。",
  }[page];
  render();
  if (!input.value && window.innerWidth <= 800) {
    const tab = $("#tiers .active");
    if (tab) $("#tiers").scrollLeft = tab.offsetLeft - 100;
  }
  if (topics[id] && /^\d+$/.test(id)) detail(topics[id], mode === "source");
  else dialog.close();
}
function closeDialog() {
  dialog.close();
  history.replaceState(null, "", "#" + page);
}
$("#close").onclick = closeDialog;
dialog.oncancel = closeDialog;
dialog.onclick = (e) => {
  if (e.target === dialog) closeDialog();
};
window.onhashchange = route;
input.oninput = render;
document.onkeydown = (e) => {
  if (e.key === "/" && !dialog.open && document.activeElement !== input) {
    e.preventDefault();
    input.focus();
  }
};
let timer;
document.addEventListener("click", async (e) => {
  const b = e.target.closest("button");
  if (!b) {
    const c = e.target.closest(".card");
    if (c && !e.target.closest("a"))
      location.hash = page + "/" + c.dataset.open;
    return;
  }
  const d = b.dataset;
  if (d.tier) {
    tier = +d.tier;
    input.value = "";
    render();
    $("#tiers .active")?.scrollIntoView({
      block: "nearest",
      inline: "nearest",
    });
  }
  if (d.code) location.hash = page + "/" + d.code + "/source";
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
    else if (dialog.open) b.parentElement.outerHTML = problem(key);
  }
  if (d.copy) {
    try {
      await navigator.clipboard.writeText(await source(d.copy));
      $("#notice").textContent = "已复制 " + d.copy + ".hpp";
    } catch {
      show("手动复制", "<pre></pre>");
      $("article pre").textContent = await source(d.copy).catch(
        () => "文件读取失败，请重试。",
      );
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
}</pre><p>默认使用 C++17、0 下标和左闭右开区间。稠密字母表默认为小写英文字母。示例若标注两个头文件，请同时插入。</p>`,
    );
});
route();
