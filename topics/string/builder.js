function openBuilder(initial) {
  const presets = [
    ["SAM 核心", ["sam_core"]],
    ["子串定位", ["sam_core", "link_tree"]],
    ["第 k 小子串", ["substring_order"]],
    ["区间出现", ["range_successor"]],
    ["多文档", ["document_index"]],
    ["多串 LCS", ["sam_lcs"]],
    ["SAM × AC", ["sam_core", "aho_corasick", "product_dp"]],
    ["公共子序列", ["subsequence_automaton", "product_dp"]],
    ["Border 树与树状数组", ["border_tree", "fail_index"]],
    ["单文本 SAM", ["sam_index"]],
    ["SAM 区间排名", ["sam_index", "wavelet_matrix"]],
  ];
  const options = Object.entries(modulesCP).concat(book.map(t =>
    [t.file, t.file === "sam" ? "SAM 全套组件" : t.title]));
  const chosen = new Set(initial);
  show("C++23 · 模板组合", `<section class="builder">
    <div class="buildPresets">${presets.map(([label], i) =>
      `<button class="pill" data-preset="${i}">${label}</button>`).join("")}</div>
    <div class="buildGrid"><div>
      <div class="buildFilter"><input type="search" aria-label="搜索组件" placeholder="输入组件名或文件名"/>
      <button class="route-link" data-reset>清空</button></div>
      <div class="buildList">${options.map(([key, label]) =>
        `<label><input type="checkbox" value="${key}"/><span>${esc(label)}<small>${key}.hpp</small></span><i></i></label>`).join("")}</div>
    </div><div class="buildOutput">
      <div class="buildBar"><b aria-live="polite"></b>
      <label><input type="checkbox" id="buildCompact" checked/>精简注释</label></div>
      <div class="buildParts"></div>
      <pre id="bundlePreview" tabindex="0"></pre>
      <div class="options"><button class="primary" data-bundle-copy="1">复制组合模板</button>
      <button class="pill" data-save>下载 .hpp</button></div>
    </div></div>
  </section>`);
  const box = $(".builder"), field = box.querySelector("input[type=search]");
  const preview = $("#bundlePreview"), counter = box.querySelector("b");
  const copy = box.querySelector("[data-bundle-copy]"), save = box.querySelector("[data-save]");
  const compact = $("#buildCompact"), list = box.querySelector(".buildList");
  const boxes = [...list.querySelectorAll("input")];
  const filter = () => {
    const q = field.value.trim().toLowerCase();
    boxes.forEach(x => x.parentElement.hidden = !x.parentElement.textContent.toLowerCase().includes(q));
  };
  let version = 0;
  async function update() {
    const ticket = ++version, names = [...chosen], keys = resolveParts(names);
    for (const x of boxes) {
      x.disabled = !chosen.has(x.value) && keys.includes(x.value);
      x.checked = x.disabled || chosen.has(x.value);
      x.parentElement.querySelector("i").textContent = x.disabled ? "依赖" : "";
    }
    for (const b of box.querySelectorAll("[data-preset]")) {
      const items = presets[b.dataset.preset][1];
      b.setAttribute("aria-pressed", chosen.size === items.length && items.every(x => chosen.has(x)));
    }
    box.querySelector(".buildParts").textContent = keys.join(" · ");
    copy.disabled = save.disabled = true;
    counter.textContent = keys.length ? "正在展开依赖…" : "未选择组件";
    preview.textContent = keys.length ? "" : "// 从左侧或上方选择组件";
    if (!keys.length) return;
    try {
      const text = await bundle(names, source, compact.checked);
      if (version !== ticket) return;
      preview.innerHTML = highlightCpp(text);
      preview.scrollTop = 0;
      counter.textContent = keys.length + " 个组件 · " + text.trimEnd().split("\n").length + " 行";
      copy.disabled = save.disabled = false;
    } catch (e) {
      if (version !== ticket) return;
      counter.textContent = "生成失败";
      preview.textContent = e.message + "，请重新选择组件。";
    }
  }
  function reset(items) {
    chosen.clear();
    items.forEach(key => chosen.add(key));
    field.value = "";
    filter();
    list.scrollTop = 0;
    update();
  }
  for (const b of box.querySelectorAll("[data-preset]"))
    b.onclick = () => reset(presets[b.dataset.preset][1]);
  box.querySelector("[data-reset]").onclick = () => reset([]);
  field.oninput = filter;
  compact.onchange = update;
  list.onchange = e => {
    const x = e.target;
    if (x.checked) chosen.add(x.value);
    else chosen.delete(x.value);
    update();
  };
  save.onclick = () => {
    const url = URL.createObjectURL(new Blob([preview.textContent], {type: "text/plain"}));
    const a = document.createElement("a");
    a.href = url;
    a.download = "cp_string.hpp";
    a.click();
    setTimeout(() => URL.revokeObjectURL(url), 1000);
  };
  dialog.addEventListener("close", () => { ++version; box.remove(); }, {once:true});
  update();
}
