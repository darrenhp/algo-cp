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
const outlineList = document.getElementById("outline-list");
const pageOutline = document.getElementById("page-outline");
const sidebar = document.getElementById("sidebar");
const menuToggle = document.getElementById("menu-toggle");
const searchInput = document.getElementById("topic-search");
const searchResults = document.getElementById("search-results");

let outlineObserver = null;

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

function buildOutline() {
  if (outlineObserver) {
    outlineObserver.disconnect();
    outlineObserver = null;
  }
  const headings = [...contentRoot.querySelectorAll("h2, h3")].filter(
    (h) => !h.closest(".topic-card")
  );
  if (headings.length === 0) {
    outlineList.innerHTML = "";
    pageOutline.style.visibility = "hidden";
    return;
  }
  pageOutline.style.visibility = "visible";

  outlineList.innerHTML = headings
    .map((h, i) => {
      const id = `sec-${i}`;
      h.id = id;
      const isSub = h.tagName === "H3";
      return `
        <li>
          <a class="outline-link ${isSub ? "is-sub" : ""}" href="#${id}" data-sec="${id}">
            ${h.innerHTML}
          </a>
        </li>
      `;
    })
    .join("");

  outlineList.querySelectorAll(".outline-link").forEach((link) => {
    link.addEventListener("click", (ev) => {
      ev.preventDefault();
      const target = document.getElementById(link.dataset.sec);
      if (target) target.scrollIntoView({ behavior: "smooth", block: "start" });
    });
  });

  outlineObserver = new IntersectionObserver(
    (entries) => {
      for (const entry of entries) {
        if (entry.isIntersecting) {
          outlineList.querySelectorAll(".outline-link").forEach((a) => {
            a.classList.toggle("is-active", a.dataset.sec === entry.target.id);
          });
          break;
        }
      }
    },
    { rootMargin: "-20% 0px -65% 0px" }
  );
  headings.forEach((h) => outlineObserver.observe(h));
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
    // Also render inline math inside the right-hand outline
    window.renderMathInElement(outlineList, {
      delimiters: [{ left: "$", right: "$", display: false }],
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

function renderChapter(id) {
  const idx = CHAPTERS.findIndex((c) => c.id === id);
  const currentIdx = idx >= 0 ? idx : 0;
  const ch = CHAPTERS[currentIdx];

  const prev = currentIdx > 0 ? CHAPTERS[currentIdx - 1] : null;
  const next = currentIdx < CHAPTERS.length - 1 ? CHAPTERS[currentIdx + 1] : null;

  const pagerHtml = `
    <nav class="chapter-pager" aria-label="章节翻页">
      ${prev ? `<a class="pager-link" href="#${prev.id}">← ${prev.num}. ${prev.title}</a>` : `<span></span>`}
      ${next ? `<a class="pager-link" href="#${next.id}">${next.num}. ${next.title} →</a>` : `<span></span>`}
    </nav>
  `;

  contentRoot.innerHTML = ch.html() + pagerHtml;

  tocList.querySelectorAll(".toc-link").forEach((a) => {
    if (a.dataset.id === ch.id) a.setAttribute("aria-current", "page");
    else a.removeAttribute("aria-current");
  });

  bindCopyButtons();
  bindCodeModalTriggers();
  buildOutline();
  renderMath();

  if (ch.id === "interactive-lab") {
    initLabs();
    renderMath();
  } else if (ch.id === "problem-index") {
    initProblemMatrix();
    renderMath();
  }

  sidebar.classList.remove("is-open");
  menuToggle.setAttribute("aria-expanded", "false");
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

menuToggle.addEventListener("click", () => {
  const open = sidebar.classList.toggle("is-open");
  menuToggle.setAttribute("aria-expanded", String(open));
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
