import { ICG_CHAPTERS } from "./chapters-icg.js";
import { ADVANCED_CHAPTERS } from "./chapters-advanced.js";
import { EXTENDED_CHAPTERS } from "./chapters-extended.js";
import { COMPLETE_CHAPTERS } from "./chapters-complete.js";
import { ULTIMATE_CHAPTERS } from "./chapters-ultimate.js";
import { OMNIBUS_CHAPTERS } from "./chapters-omnibus.js";
import { EPILOGUE_CHAPTERS } from "./chapters-epilogue.js";
import { initLabs } from "./lab-interactive.js";
import { initProblemMatrix } from "./lab-play-problems.js";
import { highlightCpp, escapeHtml } from "./utils.js";

// Order chapters cleanly: 00-08, 09-12, 13-17, 18-20, 21-23 (omnibus), 24 (epilogue), 25 (interactive-lab), 26 (problem-index), 27 (cpp-library)
const CHAPTERS = [
  ...ICG_CHAPTERS,
  ...ADVANCED_CHAPTERS.filter((c) => c.id !== "interactive-lab" && c.id !== "cpp-library"),
  ...EXTENDED_CHAPTERS,
  ...COMPLETE_CHAPTERS,
  ...ULTIMATE_CHAPTERS.filter((c) => c.id !== "problem-index"),
  ...OMNIBUS_CHAPTERS,
  ...EPILOGUE_CHAPTERS,
  ...ADVANCED_CHAPTERS.filter((c) => c.id === "interactive-lab"),
  ...ULTIMATE_CHAPTERS.filter((c) => c.id === "problem-index"),
  ...ADVANCED_CHAPTERS.filter((c) => c.id === "cpp-library")
];

const tocList = document.getElementById("toc-list");
const contentRoot = document.getElementById("content-root");
const sidebar = document.getElementById("sidebar");
const drawerBackdrop = document.getElementById("drawer-backdrop");
const drawerClose = document.getElementById("drawer-close");
const menuToggle = document.getElementById("menu-toggle");
const searchInput = document.getElementById("topic-search");
const searchResults = document.getElementById("search-results");
const topNavLinks = [...document.querySelectorAll(".top-nav a[data-nav]")];

const CHAPTER_GROUPS = {
  overview: "算法库总览",
  "sg-algebra": "I. ICG · SG 代数与图路径",
  "classic-models": "I. ICG · SG 代数与图路径",
  "bipartite-path": "I. ICG · SG 代数与图路径",
  "nimber-field": "I. ICG · SG 代数与图路径",
  "green-hackenbush": "I. ICG · SG 代数与图路径",
  "moore-welter-misere": "I. ICG · SG 代数与图路径",
  "algebraic-counting": "I. ICG · SG 代数与图路径",
  "smith-octal-nimstring": "I. ICG · SG 代数与图路径",
  "cat-and-mouse": "II. 猫鼠追逐与有环追逃",
  "surreal-partizan": "III. 超现实数与不平等",
  "thermography-canonical": "III. 超现实数与不平等",
  "mixed-hackenbush-tartan-loopy": "III. 超现实数与不平等",
  "du-surreal-trees-cutcake": "III. 超现实数与不平等",
  "zero-sum-lp": "IV. 零和 · 一般和 · 合作",
  "stochastic-nonzerosum": "IV. 零和 · 一般和 · 合作",
  "ferguson-zero-sum-complete": "IV. 零和 · 一般和 · 合作",
  "nash-coalitional-solitaire": "IV. 零和 · 一般和 · 合作",
  "sequence-lemke-everett": "IV. 零和 · 一般和 · 合作",
  "ferguson-duels-bargaining-penney": "IV. 零和 · 一般和 · 合作",
  "constructive-modeling": "V. 竞赛实战与原著终章",
  "cp-contest-advanced": "V. 竞赛实战与原著终章",
  "cp-ultimate-dp-positional": "V. 竞赛实战与原著终章",
  "cp-omnibus-complement-ulam": "V. 竞赛实战与原著终章",
  "onag-ww-ferguson-epilogue": "V. 竞赛实战与原著终章",
  "interactive-lab": "交互实验室",
  "problem-index": "真题矩阵索引",
  "cpp-library": "C++20 模板库"
};

let lastReadingId = "sg-algebra";

function setDrawerOpen(open) {
  if (!sidebar) return;
  sidebar.hidden = !open;
  if (drawerBackdrop) drawerBackdrop.hidden = !open;
  menuToggle?.setAttribute("aria-expanded", String(open));
  if (open) {
    sidebar.querySelector(".toc-link[aria-current='page']")?.focus({ preventScroll: true });
  }
}

function buildToc() {
  tocList.innerHTML = CHAPTERS.map(
    (ch) => `
      <li>
        <a class="toc-link" href="#${ch.id}" data-id="${ch.id}">
          <span class="toc-num">${ch.num}</span>
          <span>${ch.title}</span>
        </a>
      </li>
    `
  ).join("");
}

function buildInlineOutline(ch) {
  if (ch.id === "overview") return;
  const headings = [...contentRoot.querySelectorAll("h2")];
  if (headings.length < 2) return;
  const headingItems = headings.map((h, i) => {
    const secId = `sec-${i}`;
    h.id = secId;
    return `<a class="inline-outline-link" href="#${secId}" data-sec="${secId}">${h.innerHTML}</a>`;
  }).join("");

  const details = document.createElement("details");
  details.className = "inline-outline";
  details.innerHTML = `
    <summary>本页小节目录 · ${headings.length} 节</summary>
    <div class="inline-outline-list">${headingItems}</div>
  `;
  const h1 = contentRoot.querySelector("#main-heading");
  if (h1 && h1.nextSibling) {
    h1.parentNode.insertBefore(details, h1.nextSibling);
  }
  details.querySelectorAll(".inline-outline-link").forEach((link) => {
    link.addEventListener("click", (ev) => {
      ev.preventDefault();
      document.getElementById(link.dataset.sec)?.scrollIntoView({ behavior: "smooth", block: "start" });
    });
  });
}

function renderMath() {
  if (typeof window.renderMathInElement === "function") {
    window.renderMathInElement(contentRoot, {
      delimiters: [
        { left: "$$", right: "$$", display: true },
        { left: "$", right: "$", display: false }
      ],
      throwOnError: false
    });
  }
}

function bindCopyButtons() {
  contentRoot.querySelectorAll("[data-copy]").forEach((btn) => {
    btn.addEventListener("click", async () => {
      const code = btn.closest(".code-block")?.querySelector("pre")?.textContent ?? "";
      try {
        await navigator.clipboard.writeText(code);
        const orig = btn.textContent;
        btn.textContent = "已复制 ✓";
        setTimeout(() => { btn.textContent = orig; }, 1600);
      } catch {
        btn.textContent = "复制失败";
      }
    });
  });
}

function initOverviewCatalog() {
  const aside = contentRoot.querySelector(".catalog-aside");
  const catBtns = [...contentRoot.querySelectorAll(".catalog-aside button[data-cat]")];
  const groups = [...contentRoot.querySelectorAll(".cat-group")];
  const rows = [...contentRoot.querySelectorAll(".cat-row")];
  const searchEl = contentRoot.querySelector("#cat-search");
  const tierEl = contentRoot.querySelector("#cat-tier");
  const emptyEl = contentRoot.querySelector("#cat-empty");
  if (!aside || !groups.length) return;

  const chMap = Object.fromEntries(CHAPTERS.map((c) => [c.id, c]));
  rows.forEach((r) => {
    const cid = r.getAttribute("href")?.slice(1);
    const ch = chMap[cid];
    r.dataset.search = `${r.textContent} ${ch?.summary || ""} ${(ch?.keywords || []).join(" ")}`.toLowerCase();
  });

  let activeCat = -1;
  function applyCatalogFilter() {
    const q = (searchEl?.value || "").trim().toLowerCase();
    const tier = Number(tierEl?.value || 0);
    const tokens = q ? q.split(/\s+/).filter(Boolean) : [];
    let totalVisible = 0;

    groups.forEach((grp) => {
      const gi = Number(grp.dataset.group);
      const grpMatch = activeCat === -1 || activeCat === gi;
      let grpVis = 0;
      grp.querySelectorAll(".cat-row").forEach((row) => {
        const tierOk = !tier || Number(row.dataset.tier) === tier;
        const kwOk = tokens.every((tk) => (row.dataset.search || "").includes(tk));
        const show = grpMatch && tierOk && kwOk;
        row.hidden = !show;
        if (show) { grpVis++; totalVisible++; }
      });
      grp.hidden = grpVis === 0;
      const small = grp.querySelector("h2 small");
      if (small) small.textContent = String(grpVis);
    });
    if (emptyEl) emptyEl.hidden = totalVisible > 0;
  }

  catBtns.forEach((btn) => {
    btn.addEventListener("click", () => {
      activeCat = Number(btn.dataset.cat);
      catBtns.forEach((b) => b.classList.toggle("active", b === btn));
      applyCatalogFilter();
    });
  });
  searchEl?.addEventListener("input", applyCatalogFilter);
  tierEl?.addEventListener("change", applyCatalogFilter);
}

function updateTopNav(chId) {
  const isSpecial = ["overview", "interactive-lab", "problem-index", "cpp-library"].includes(chId);
  if (!isSpecial) lastReadingId = chId;
  const readingNav = topNavLinks.find((a) => a.dataset.nav === "reading");
  if (readingNav) readingNav.href = `#${lastReadingId}`;

  topNavLinks.forEach((a) => {
    const navKey = a.dataset.nav;
    const isCurrent = navKey === chId || (navKey === "reading" && !isSpecial);
    a.classList.toggle("current", isCurrent);
  });
}

function renderChapter(id) {
  const idx = CHAPTERS.findIndex((c) => c.id === id);
  const currentIdx = idx >= 0 ? idx : 0;
  const ch = CHAPTERS[currentIdx];
  const isOverview = ch.id === "overview";

  contentRoot.classList.toggle("is-catalog", isOverview);
  contentRoot.classList.toggle("reading-sheet", !isOverview);

  const prev = currentIdx > 0 ? CHAPTERS[currentIdx - 1] : null;
  const next = currentIdx < CHAPTERS.length - 1 ? CHAPTERS[currentIdx + 1] : null;

  const crumbHtml = isOverview ? "" : `
    <div class="crumb">
      <a href="#overview">算法库</a>
      <span aria-hidden="true">›</span>
      <span>${CHAPTER_GROUPS[ch.id] || "专题正文"}</span>
      <span aria-hidden="true">›</span>
      <span class="crumb-cur">第 ${ch.num} 章</span>
      <button type="button" class="crumb-toc-btn" id="crumb-toc-btn">切换章节 ▾</button>
    </div>
  `;

  const pagerHtml = isOverview ? "" : `
    <nav class="chapter-pager" aria-label="章节翻页">
      ${prev ? `<a class="pager-link" href="#${prev.id}">← ${prev.num}. ${prev.title}</a>` : `<span></span>`}
      ${next ? `<a class="pager-link" href="#${next.id}">${next.num}. ${next.title} →</a>` : `<span></span>`}
    </nav>
  `;

  contentRoot.innerHTML = crumbHtml + ch.html() + pagerHtml;

  tocList.querySelectorAll(".toc-link").forEach((a) => {
    if (a.dataset.id === ch.id) a.setAttribute("aria-current", "page");
    else a.removeAttribute("aria-current");
  });
  updateTopNav(ch.id);

  contentRoot.querySelector("#crumb-toc-btn")?.addEventListener("click", () => setDrawerOpen(sidebar.hidden));

  buildInlineOutline(ch);
  bindCopyButtons();
  bindCodeModalTriggers();
  renderMath();

  if (ch.id === "overview") {
    initOverviewCatalog();
    renderMath();
  } else if (ch.id === "interactive-lab") {
    initLabs();
    renderMath();
  } else if (ch.id === "problem-index") {
    initProblemMatrix();
    renderMath();
  }

  setDrawerOpen(false);
  window.scrollTo({ top: 0, behavior: "instant" });
}

function currentRouteId() {
  const hash = window.location.hash.replace(/^#/, "");
  return hash || "overview";
}

window.addEventListener("hashchange", () => {
  const id = currentRouteId();
  if (CHAPTERS.some((c) => c.id === id) || id === "overview") {
    renderChapter(id);
  }
});

menuToggle?.addEventListener("click", () => setDrawerOpen(sidebar.hidden));
drawerClose?.addEventListener("click", () => setDrawerOpen(false));
drawerBackdrop?.addEventListener("click", () => setDrawerOpen(false));
document.addEventListener("keydown", (ev) => {
  if (ev.key === "Escape" && sidebar && !sidebar.hidden) setDrawerOpen(false);
});

// Theme switcher
const themeBtns = document.querySelectorAll(".theme-btn");
function applyTheme(mode) {
  if (mode === "auto") document.documentElement.removeAttribute("data-theme");
  else document.documentElement.setAttribute("data-theme", mode);
  localStorage.setItem("cp-game-theme", mode);
  themeBtns.forEach((b) => b.setAttribute("aria-pressed", String(b.dataset.theme === mode)));
}
themeBtns.forEach((b) => b.addEventListener("click", () => applyTheme(b.dataset.theme)));
applyTheme(localStorage.getItem("cp-game-theme") || "light");

// Search / Command Jump
function updateSearch() {
  const q = searchInput.value.trim().toLowerCase();
  if (!q) {
    searchResults.hidden = true;
    searchResults.innerHTML = "";
    return;
  }
  const matches = CHAPTERS.filter((ch) =>
    ch.title.toLowerCase().includes(q) ||
    ch.summary.toLowerCase().includes(q) ||
    ch.keywords.some((k) => k.toLowerCase().includes(q))
  );
  if (matches.length === 0) {
    searchResults.innerHTML = `<div class="search-item">未找到匹配专题</div>`;
  } else {
    searchResults.innerHTML = matches.map((ch) => `
      <button type="button" class="search-item" data-goto="${ch.id}">
        <strong>${ch.num}. ${ch.title}</strong>
        <small>${ch.summary}</small>
      </button>
    `).join("");
  }
  searchResults.hidden = false;
  searchResults.querySelectorAll("[data-goto]").forEach((btn) => {
    btn.addEventListener("click", () => {
      window.location.hash = "#" + btn.dataset.goto;
      searchResults.hidden = true;
      searchInput.value = "";
    });
  });
}

searchInput.addEventListener("input", updateSearch);
searchInput.addEventListener("focus", updateSearch);
document.addEventListener("click", (ev) => {
  if (!ev.target.closest(".search-box")) searchResults.hidden = true;
});
document.addEventListener("keydown", (ev) => {
  if ((ev.key === "/" || (ev.key.toLowerCase() === "k" && (ev.metaKey || ev.ctrlKey))) &&
      document.activeElement !== searchInput &&
      !["INPUT", "TEXTAREA"].includes(document.activeElement?.tagName)) {
    ev.preventDefault();
    searchInput.focus();
  }
});

// Native <dialog> code modal viewer
const codeModal = document.getElementById("code-modal");
const codeModalTitle = document.getElementById("code-modal-title");
const codeModalMeta = document.getElementById("code-modal-meta");
const codeModalContent = document.getElementById("code-modal-content");
const codeModalCopy = document.getElementById("code-modal-copy");
const codeModalDl = document.getElementById("code-modal-dl");
const cppCache = new Map();
let activeRawCode = "";

if (codeModal) {
  // Light-dismiss fallback for browsers without closedby="any"
  if (!("closedBy" in HTMLDialogElement.prototype)) {
    codeModal.addEventListener("click", (ev) => {
      if (ev.target === codeModal) codeModal.close();
    });
  }
  codeModalCopy?.addEventListener("click", async () => {
    if (!activeRawCode) return;
    try {
      await navigator.clipboard.writeText(activeRawCode);
      const orig = codeModalCopy.textContent;
      codeModalCopy.textContent = "已复制 ✓";
      setTimeout(() => { codeModalCopy.textContent = orig; }, 1600);
    } catch {
      codeModalCopy.textContent = "复制失败";
    }
  });
}

async function openCodeModal(path) {
  if (!codeModal) return;
  const filename = path.split("/").pop();
  codeModalTitle.textContent = path;
  codeModalMeta.textContent = "加载中...";
  codeModalContent.textContent = "正在读取源码...";
  codeModalDl.href = `./${path}`;
  codeModalDl.setAttribute("download", filename);
  activeRawCode = "";
  codeModal.showModal();

  try {
    let text = cppCache.get(path);
    if (text === undefined) {
      const resp = await fetch(`./${path}`);
      if (!resp.ok) throw new Error(`HTTP ${resp.status}`);
      text = await resp.text();
      cppCache.set(path, text);
    }
    activeRawCode = text;
    const lines = text.split("\n").length;
    const bytes = new Blob([text]).size;
    codeModalMeta.textContent = `${lines} 行 · ${(bytes / 1024).toFixed(1)} KB`;
    codeModalContent.innerHTML = highlightCpp(text);
  } catch (err) {
    codeModalMeta.textContent = "读取失败";
    codeModalContent.innerHTML = escapeHtml(`无法加载 ${path} (${err.message})，请尝试直接点击右上角「下载文件」或下载完整 zip 压缩包。`);
  }
}

function bindCodeModalTriggers() {
  contentRoot.querySelectorAll(".code-modal-trigger").forEach((btn) => {
    btn.addEventListener("click", () => openCodeModal(btn.dataset.cpp));
  });
}

buildToc();
renderChapter(currentRouteId());
