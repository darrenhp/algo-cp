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
  all: "全部模板",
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
const colors = ["", "#3582be", "#986319", "#a13b91", "#d73739"];
const badge = (x) =>
  `<span class="badge" style="color:${document.documentElement.classList.contains("dark") ? ["", "#8bcaff", "#ffc56d", "#fa9dde", "#ff9082"][band(x)] : colors[band(x)]}">CF ${x.rating}</span>`;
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
  render();
};
$("#setup").innerHTML = icon("book", 20);
$("#setup").onclick = () => (location.hash = "guide");
$("#search").insertAdjacentHTML("afterbegin", icon("search", 17));
if (!navigator.platform.includes("Mac")) $("kbd").textContent = "Ctrl K";
$(".facts").innerHTML =
  `<span>${icon("code", 17)} ${catalog.length} 个模板</span><span>${icon("all", 15)} ${Object.keys(groups).length - 1} 个专题</span><span>${icon("core", 16)} GNU C++20</span>`;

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

const shapes = [
  [
    [
      [28, 4],
      [13, 19],
      [43, 19],
      [5, 34],
      [22, 34],
      [51, 34],
    ],
    "01 02 13 14 25",
    "01 14",
  ],
  [
    [
      [5, 19],
      [22, 5],
      [22, 33],
      [40, 5],
      [40, 33],
      [57, 19],
    ],
    "01 02 12 13 14 24 35 45",
    "02 24 45",
  ],
  [
    [
      [6, 7],
      [28, 7],
      [50, 7],
      [6, 31],
      [28, 31],
      [50, 31],
    ],
    "01 12 03 14 25 34 45",
    "01 14 45",
  ],
  [
    [
      [6, 20],
      [24, 5],
      [24, 33],
      [48, 20],
    ],
    "01 02 12 13 23",
    "01 13",
  ],
  [
    [
      [5, 30],
      [17, 8],
      [34, 21],
      [52, 5],
      [52, 33],
    ],
    "01 02 12 23 24 34",
    "02 23",
  ],
  [
    [
      [6, 18],
      [21, 4],
      [21, 32],
      [39, 18],
      [55, 4],
      [55, 32],
    ],
    "01 02 12 13 23 34 35 45",
    "13 23 34 35",
  ],
  [
    [
      [6, 5],
      [6, 20],
      [6, 35],
      [47, 5],
      [47, 20],
      [47, 35],
    ],
    "03 04 13 15 24 25",
    "03 15 24",
  ],
  [
    [
      [5, 20],
      [19, 5],
      [36, 5],
      [51, 20],
      [36, 34],
      [19, 34],
    ],
    "01 12 23 34 45 50 14 25",
    "01 12 23",
  ],
];
function mini(x) {
  const [pts, edges, path] =
    shapes[x.category === "matching" ? 6 : catalog.indexOf(x) % shapes.length];
  return `<svg width="55" height="36" viewBox="0 0 62 40" aria-hidden="true">${edges
    .split(" ")
    .map(
      (e) =>
        `<path d="M${pts[e[0]]}L${pts[e[1]]}" stroke="${path.includes(e) ? "var(--accent)" : "var(--link)"}" stroke-width="1.8"/>`,
    )
    .join(
      "",
    )}${pts.map(([a, b], i) => `<circle cx="${a}" cy="${b}" r="3.5" stroke-width="1.8" stroke="${path.includes(i) ? "var(--accent)" : "var(--muted)"}" fill="var(--card)"/>`).join("")}</svg>`;
}
function favorite(x) {
  const yes = saved.has(x.id);
  return `<button class="fav ${yes ? "selected" : ""}" data-save="${x.id}" title="${yes ? "取消收藏" : "收藏"}" aria-pressed="${yes}">${icon("save", 18, yes)}</button>`;
}
function card(x) {
  return `<article><div class="row">${mini(x)}<div class="tagline">${badge(x)}${favorite(x)}</div></div>
  <h3><a href="#${x.id}">${x.title}</a></h3><div class="en">${x.name}</div>
  <p>${x.desc}</p><div class="row bottom"><span class="cost">${x.cost}</span><button data-copy="${x.id}">${icon("copy", 15)}复制代码</button></div></article>`;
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
function exercises(x) {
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
      return `<a href="${base + suffix}" target="_blank" rel="noopener">${title} ${label} ↗</a>`;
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
        : `<section class="stage"><h3>${stages[i - 1][0]} · ${a.filter((x) => done.has(x.id)).length}/${a.length}</h3><p>${stages[i - 1][1]}</p>${(pendingOnly ? remaining : a).map((x) => `<div class="row"><input type="checkbox" aria-label="掌握${x.title}" data-done="${x.id}" ${done.has(x.id) ? "checked" : ""}><div class="task"><a href="#${x.id}">${x.title}</a><div class="exercises">${exercises(x)}</div></div>${badge(x)}${favorite(x)}</div>`).join("")}</section>`;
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
function render() {
  document
    .querySelectorAll("nav a")
    .forEach((a) => a.classList.toggle("active", a.hash === "#" + tab));
  const terms = input.value.trim().toLowerCase().split(/\s+/);
  const pool = catalog.filter(
    (x) =>
      (tab !== "saved" || saved.has(x.id)) &&
      terms.every((q) =>
        [
          x.title,
          x.name,
          x.path,
          x.desc,
          x.note,
          x.example,
          x.problem,
          x.problem.replaceAll("/", ""),
          groups[x.category],
          x.rating,
        ]
          .join(" ")
          .toLowerCase()
          .includes(q),
      ),
  );
  const byGroup = (x) => group === "all" || x.category === group,
    byLevel = (x) => !level || band(x) === level;
  $("aside").innerHTML =
    '<h3>算法专题</h3><div class="filters">' +
    Object.entries(groups)
      .map(
        ([k, v]) =>
          `<button data-group="${k}" class="${group === k ? "active" : ""}">${icon(k, 17)}${v}<small>${pool.filter((x) => byLevel(x) && (k === "all" || x.category === k)).length}</small></button>`,
      )
      .join("") +
    '</div><hr><h3 title="仅供训练参考，非官方难度">CF 参考评分</h3><div class="filters">' +
    bands
      .map(
        (label, i) =>
          `<button data-level="${i}" class="${level === i ? "active" : ""}">${esc(label)}<small>${pool.filter((x) => byGroup(x) && (!i || band(x) === i)).length}</small></button>`,
      )
      .join("") +
    "</div>";
  const xs = pool.filter((x) => byGroup(x) && byLevel(x));
  const cmp = {
    low: (a, b) => a.rating - b.rating,
    high: (a, b) => b.rating - a.rating,
    az: (a, b) => a.name.localeCompare(b.name),
  }[$("select").value];
  if (cmp) xs.sort(cmp);
  const title =
    tab === "saved"
      ? "我的收藏"
      : tab === "road"
        ? "训练路线"
        : input.value
          ? "搜索结果"
          : groups[group];
  $(".sectionhead h2").innerHTML = title + "<small>" + xs.length + "</small>";
  $("#cards").innerHTML = xs.length
    ? tab === "road"
      ? training(xs)
      : xs.map(card).join("")
    : `<section class="empty">${tab === "saved" && !saved.size ? "还没有收藏。点击模板右上角的书签即可保存。" : "没有匹配的模板，请调整筛选条件。"}<button data-reset>查看全部模板</button></section>`;
}
function highlight(code) {
  return esc(code).replace(
    /\/\*[\s\S]*?\*\/|\/\/[^\n]*|"[^"\n]*"|\b(?:if|else|for|while|return|struct|class|auto|int|long|const|void|template|typename|bool|using|namespace|static|constexpr|true|false|break|continue|explicit|unsigned|public|private|double|size_t|include|define|ifndef|endif)\b|\b\d+\b/g,
    (s) =>
      `<span class="${s[0] == "/" ? "comment" : s[0] == '"' ? "str" : /^\d/.test(s) ? "num" : "kw"}">${s}</span>`,
  );
}
function show(x) {
  const close = `<button data-close title="关闭">${icon("close", 21)}</button>`;
  $("#detail").innerHTML = x
    ? `<div class="heading"><h2>${x.title}</h2>${favorite(x)}<button class="primary" data-copy="${x.id}">${icon("copy", 16)}复制模板</button>${close}</div>
  <div class="content"><div class="tagline">${badge(x)}<strong>${groups[x.category]}</strong><code>${x.cost}</code></div>
  <p>${x.desc}${x.note}</p>
  <div class="exercises">${exercises(x)}</div>
  <div class="codebar">调用示例<div class="actions"><button data-run="${x.id}">复制完整程序</button><button data-example="${x.id}">${icon("copy", 15)}复制示例</button></div></div><pre>${highlight(x.example)}</pre>
  <div class="codebar"><code>${x.path}</code><button data-download="${x.id}">下载 .hpp ↓</button></div>
  <p>${x.id === "gomory_hu" ? "GraphKit · 内含 hitonanode 最大流 · MIT" : x.code.includes("hitonanode/cplib-cpp") ? "改编自 hitonanode/cplib-cpp · MIT" : "GraphKit · cp 命名空间"} · ${x.code.trim().split("\n").length} 行</p><pre>${highlight(x.code)}</pre></div>`
    : `<div class="heading"><h2>使用指南</h2>${close}</div><div class="content"><h3>复制与提交</h3><p>将完整模板粘贴在 main 前，再把调用示例放进 main。使用 GNU C++20，顶点默认从 0 开始，区间左闭右开。每份模板都含依赖，同一份公共依赖会自动去重。第三方代码保留原接口和授权说明。</p><h3>Compro Snippet from File</h3><p>把 VS Code 扩展的 snippetDirectory 设为仓库中 snippets 的绝对路径，snippetExtensions 设为 ["hpp"]。重新打开编辑器后运行 Insert snippet。</p><h3>训练与搜索</h3><p>CF 评分为建议学习难度，并非官方题目评分。训练路线按阶段分组，勾选已掌握的算法。进度、主题和收藏只保存在当前浏览器。按 / 或 Ctrl / ⌘ + K 搜索，Esc 关闭详情。</p></div>`;
  if (!dialog.open) dialog.showModal();
  dialog.scrollTop = 0;
}
function route() {
  const key = location.hash.slice(1) || "library",
    x = catalog.find((x) => x.id === key);
  if (x || key === "guide") {
    show(x);
    return;
  }
  if (dialog.open) dialog.close();
  if (tab !== key) {
    group = "all";
    level = 0;
    input.value = "";
  }
  tab = ["saved", "road"].includes(key) ? key : "library";
  render();
}
function closeDetail() {
  location.hash = tab;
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
  const filterScroll = Array.from(
    document.querySelectorAll(".filters"),
    (x) => x.scrollLeft,
  );
  if ("pending" in d) pendingOnly = !pendingOnly;
  if (d.group) group = d.group;
  if (d.level) level = +d.level;
  if (d.save) {
    saved.has(d.save) ? saved.delete(d.save) : saved.add(d.save);
    write("saved", [...saved]);
    if (dialog.open)
      btn.outerHTML = favorite(catalog.find((x) => x.id === d.save));
  }
  const x = catalog.find(
    (x) => x.id === (d.example || d.copy || d.download || d.run),
  );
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
  if (
    (e.key === "/" && document.activeElement !== input) ||
    ((e.ctrlKey || e.metaKey) && e.key === "k")
  ) {
    e.preventDefault();
    input.focus();
    input.select();
  }
};
render();
route();
