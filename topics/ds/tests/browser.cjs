const { chromium } = require("playwright"),
  assert = require("node:assert");
(async () => {
  const browser = await chromium.launch();
  try {
    const page = await browser.newPage();
    const errors = [];
    page.on("pageerror", (e) => errors.push(e.message));
    await page.goto("file://" + process.cwd() + "/docs/index.html");
    const n = await page.locator(".entry").count();
    console.log(n, errors);
    const items = require("../web/catalog.json");
    assert.equal(n, items.length);
    await page
      .context()
      .grantPermissions(["clipboard-read", "clipboard-write"]);
    await page.locator('[data-save="chairman"]').click();
    await page.locator('.entry a[href="#chairman"]').click();
    await page.waitForSelector("#lab-result");
    await page.locator("#lab-left").fill("7");
    assert(
      (await page.locator("#lab-result").innerText()).includes("答案为 3"),
    );
    await page.locator("[data-master]").click();
    await page.locator("[data-run]").click();
    assert(
      (await page.evaluate(() => navigator.clipboard.readText())).includes(
        "int main()",
      ),
    );
    const snippet = await page.evaluate(() => navigator.clipboard.readText());
    assert(
      snippet.includes("namespace cp {") &&
        snippet.includes("cp::Chairman<int>"),
    );
    const download = page.waitForEvent("download");
    await page.locator("[data-download]").click();
    assert.equal((await download).suggestedFilename(), "chairman.hpp");
    await page.reload();
    assert.equal(
      await page.locator("[data-master]").getAttribute("aria-pressed"),
      "true",
    );
    await page.locator(".back").click();
    await page.waitForSelector(".entry");
    assert.equal(
      await page.locator('[data-save="chairman"]').getAttribute("aria-pressed"),
      "true",
    );
    await page.locator("#rating").selectOption("6");
    assert.equal(
      await page.locator(".entry").count(),
      items.filter((x) => x.rating >= 2800).length,
    );
    await page.locator("#rating").selectOption("0");
    for (const width of [1440, 390]) {
      await page.setViewportSize({ width, height: 900 });
      await page.locator('[data-leaf="4"]').click();
      await page.locator('a[href="#road"]').first().click();
      await page.waitForSelector(".task");
      assert.equal(await page.locator(".task").count(), n);
      await page.locator('nav a[href="#library"]').click();
      await page.waitForSelector(".entry");
      await page.locator("#search input").fill("beats");
      await page.locator(".entry a").first().click();
      await page.waitForSelector(".paper");
      await page.locator("[data-mode=source]").click();
      assert(
        (await page.locator("#snippet pre").innerText()).includes(
          "RangeChminChmaxAddRangeSum",
        ),
      );
      await page.locator(".back").click();
      await page.locator("#search input").fill("");
      await page.waitForSelector(".entry");
    }
    await page.locator("#search input").fill("lazy_segtree");
    await page.locator('.entry a[href="#lazy_segtree"]').click();
    await page.waitForSelector("#tag-result");
    assert((await page.locator("#tag-result").innerText()).includes("2x + 6"));
    await page.locator("#first-op").selectOption("set");
    assert((await page.locator("#tag-result").innerText()).includes("0x + 10"));
    await page.locator("#second-op").selectOption("set");
    assert((await page.locator("#tag-result").innerText()).includes("0x + 5"));
    await page.evaluate(() => (location.hash = "doubling"));
    await page.locator("#jump-steps").fill("0");
    assert(
      (await page.locator("#jump-result").innerText()).includes(
        "起点在环外 · 入环点 2 · 到环距离 2 · 环长 3",
      ),
    );
    await page.locator("#jump-start").fill("3");
    assert(
      (await page.locator("#jump-result").innerText()).includes(
        "起点在环内 · 入环点 3 · 到环距离 0",
      ),
    );
    await page.locator("#jump-start").fill("0");
    assert(
      (await page.locator("#jump-result").innerText()).includes(
        "终点 0，累计权值 0",
      ),
    );
    await page.locator("#jump-steps").fill("5");
    assert(
      (await page.locator("#jump-result").innerText()).includes(
        "终点 2，累计权值 14",
      ),
    );
    await page.locator(".back").click();
    const search = page.locator("#search input");
    await page.locator("#solutions summary").click();
    await page
      .locator('#solution-list a[href="#solution/lazy_segtree"]')
      .click();
    await page.waitForSelector(".solution");
    assert(
      (await page.locator(".solution").innerText()).includes("翻转与逆序对"),
    );
    await page.locator(".back").click();
    for (const query of [
      "猫树",
      "不交稀疏表",
      "不相交 ST 表",
      "Disjoint Sparse Table",
      "DST",
    ]) {
      await search.fill(query);
      assert.equal(
        await page.locator(".entry a").first().getAttribute("href"),
        "#disjoint_sparse_table",
      );
    }
    await page.locator(".entry a").first().click();
    await page.waitForSelector("#dst-result");
    assert(
      (await page.locator("#dst-result").innerText()).includes("分割点 m = 4"),
    );
    await page.locator("#dst-r").fill("4");
    assert(
      (await page.locator("#dst-result").innerText()).includes("分割点 m = 2"),
    );
    await page.locator("#dst-l").fill("7");
    assert.equal(
      await page.locator("#dst-result strong").innerText(),
      "[7,8) → H",
    );
    await page.locator(".back").click();
    await search.fill("cp::PartialUnionFind");
    await page.locator('.entry a[href="#partial_unionfind"]').click();
    await page
      .locator('.paper a[href="#solution/parallel_first_true"]')
      .click();
    await page.waitForSelector(".solution");
    assert((await page.locator(".solution").innerText()).includes("并行二分"));
    await page.locator(".back").click();
    await search.fill("LazySegTree");
    assert.equal(
      await page.locator(".entry a").first().getAttribute("href"),
      "#lazy_segtree",
    );
    await search.fill("CF1100F");
    assert.equal(
      await page.locator('.entry a[href="#range_xor_basis"]').count(),
      1,
    );
    await search.fill("实战题解");
    const solutionTopics = new Set(
      Object.keys(require("../examples/cases.json")).map(
        (name) =>
          require("node:fs")
            .readFileSync(
              require("node:path").join(
                __dirname,
                "../examples",
                name + ".cpp",
              ),
              "utf8",
            )
            .split("\n")[0],
      ),
    );
    assert.equal(await page.locator(".entry").count(), solutionTopics.size);
    await page.locator('.entry a[href="#binary_lifting"]').click();
    await page.locator("[data-reveal]").last().click();
    assert((await page.locator(".solution").innerText()).includes("702E"));
    await page.locator("[data-solution]").click();
    const program = await page.evaluate(() => navigator.clipboard.readText());
    assert(
      program.includes("class BinaryLifting") &&
        program.includes("int main()") &&
        !program.includes('#include "snippets/'),
    );
    const cpp = page.waitForEvent("download");
    await page.locator("[data-cpp]").click();
    const file = await cpp;
    assert.equal(file.suggestedFilename(), "binary_lifting_cf702e.cpp");
    assert.equal(
      require("node:fs").readFileSync(await file.path(), "utf8"),
      program,
    );
    await page.locator('#snippet [data-mode="solution-1"]').click();
    assert((await page.locator(".solution").innerText()).includes("ABC241"));
    assert(
      await page.evaluate(
        () => document.documentElement.scrollWidth <= innerWidth,
      ),
    );
    await page.evaluate(() => (location.hash = "solution/time_segment_tree"));
    await page.waitForSelector("#time-result");
    assert(
      (await page.locator("#time-result").innerText()).includes("无法二染色"),
    );
    await page.locator("#time-step").fill("6");
    assert(
      (await page.locator("#time-result").innerText()).includes("可以二染色"),
    );
    await page.locator("[data-solution]").click();
    const multi = await page.evaluate(() => navigator.clipboard.readText());
    assert(
      multi.includes("class RollbackParity") &&
        multi.includes("class TimeSegmentTree") &&
        !multi.includes('#include "snippets/'),
    );
    await page.evaluate(() => (location.hash = "persistent_affine"));
    await page.waitForFunction(() => current?.id === "persistent_affine");
    const cost = page.locator("#copy-cost");
    assert((await cost.innerText()).includes("新增 7 个节点"));
    await page.locator("#copy-multiply").uncheck();
    assert((await cost.innerText()).includes("新增 5 个节点"));
    await page.locator("#copy-multiply").check();
    await page.locator("#copy-l").fill("0");
    await page.locator("#copy-r").fill("8");
    assert(
      (await page.locator("#copy-result").innerText()).includes("区间总和 72"),
    );
    assert((await cost.innerText()).includes("新增 0 个节点"));
    await page.locator("#copy-r").fill("0");
    assert(
      (await page.locator("#copy-result").innerText()).includes("区间总和 68"),
    );
    for (const id of await page.evaluate(() => catalog.map((x) => x.id))) {
      await page.evaluate((x) => (location.hash = x), id);
      await page.waitForFunction((x) => current?.id === x, id);
      assert(
        await page.evaluate(
          () => document.documentElement.scrollWidth <= innerWidth,
        ),
        id,
      );
    }
    await page.evaluate(() => (location.hash = "xor_segtree"));
    const source = [5, -8, 4, -2, 3, -6, 2, -1];
    const cells = page.locator("#xor-result .cells").last();
    let permutation = source.slice();
    for (const k of [0, 1, 0, 2, 0, 1, 0, 2]) {
      await page.locator(`#xor-buttons [data-bit="${k}"]`).click();
      const w = 2 ** k;
      for (let i = 0; i < 8; i += 2 * w) {
        const pair = permutation.slice(i, i + 2 * w);
        permutation.splice(i, 2 * w, ...pair.slice(w), ...pair.slice(0, w));
      }
      assert.deepEqual(
        (await cells.locator("span").allTextContents()).map(Number),
        permutation,
      );
      let best = 0,
        ending = 0;
      for (const x of permutation) {
        ending = Math.max(0, ending + x);
        best = Math.max(best, ending);
      }
      assert.equal(
        (await cells.locator(".chosen").allTextContents()).reduce(
          (s, x) => s + Number(x),
          0,
        ),
        best,
      );
    }
    await page.evaluate(() => (location.hash = "dynamic_wavelet_matrix"));
    await page.waitForSelector("#wm-result strong");
    for (const [pos, v, l, r, k] of [
      [0, 7, 0, 9, 8],
      [8, 0, 8, 9, 0],
      [3, 2, 1, 8, 2],
      [6, 7, 0, 7, 4],
    ]) {
      for (const [id, x] of Object.entries({
        pos,
        value: v,
        left: l,
        right: r,
        k,
      }))
        await page.locator("#wm-" + id).fill(String(x));
      const a = [4, 1, 4, 2, 7, 1, 6, 3];
      a.splice(pos, 0, v);
      assert.equal(
        await page.locator("#wm-result strong").innerText(),
        "答案为 " + a.slice(l, r).sort((a, b) => a - b)[k],
      );
      assert.equal(await page.locator("#wm-result .inserted").count(), 4);
    }
    await page.locator('.paper a[href="#solution/dynamic_kth_p2617"]').click();
    await page.waitForSelector(".solution");
    assert(
      (await page.locator(".solution strong").innerText()).includes(
        "离线整体二分",
      ),
    );
    await page.evaluate(() => (location.hash = "tropical_matrix"));
    const word = page.locator("#matrix-word"),
      split = page.locator("#matrix-cut");
    for (const [s, cost] of [
      ["201676", 2],
      ["20162017", 1],
      ["2017", 0],
      ["2016", -1],
    ]) {
      await word.selectOption(s);
      for (let k = 0; k <= s.length; k++) {
        await split.fill(String(k));
        const result = await page.locator("#matrix-result strong").innerText();
        assert(
          result.includes(cost < 0 ? "答案为 -1" : "最少删除 " + cost),
          result,
        );
      }
    }
    await page.evaluate(() => (location.hash = "monoid"));
    await page.locator(".paper .chooser summary").first().click();
    await page.locator("[data-recipe]").first().click();
    const sample = await page.evaluate(() => navigator.clipboard.readText());
    assert(
      sample.includes("cp::SegTree<M>") &&
        sample.includes("struct AffineMonoid"),
    );
    await page.evaluate(() => {
      location.hash = "saved";
    });
    await page.waitForSelector("[data-pack]");
    await page.evaluate(() => {
      saved.clear();
      for (const id of [
        "lazy_segtree",
        "rectangle_union",
        "beats",
        "history_beats",
        "range_add_gcd",
        "range_mex",
        "max_subarray",
      ])
        saved.add(id);
      render();
    });
    await page.locator('[data-pack="copy"]').click();
    const pack = await page.evaluate(() => navigator.clipboard.readText());
    assert.equal(pack.match(/struct segtree \{/g)?.length, 1);
    assert.equal(pack.match(/struct ProductMonoid \{/g)?.length, 1);
    assert.equal(pack.match(/class segtree_beats /g)?.length, 1);
    assert(!pack.includes('#include "'));
    assert.equal(pack.match(/struct lazy_segtree \{/g)?.length, 1);
    assert.equal(pack.match(/#include <vector>/g)?.length, 1);
    assert(
      pack.includes("RangeChminChmaxAddRangeSum") &&
        pack.includes("AreaOfUnionOfRectangles"),
    );
    await page.locator("#search input").fill("beats");
    await page.locator('[data-pack="copy"]').click();
    assert(
      !(await page.evaluate(() => navigator.clipboard.readText())).includes(
        "AreaOfUnionOfRectangles",
      ),
    );
    await page.evaluate(() => (location.hash = "range_add_gcd"));
    await page.waitForSelector('[data-copy="range_add_gcd"]');
    await page.locator("[data-mode=source]").click();
    const own = await page.locator("#snippet pre").innerText();
    assert(
      own.includes('include "segtree.hpp"') &&
        own.includes("ProductMonoid") &&
        !own.includes("struct segtree {"),
    );
    await page.locator("[data-mode=expanded]").click();
    await page.locator("[data-copy]").click();
    const full = await page.evaluate(() => navigator.clipboard.readText());
    assert.equal(full.match(/struct segtree \{/g)?.length, 1);
    assert(!full.includes('#include "') && full.includes("class RangeAddGCD"));
    assert.equal(
      (await page.locator("#snippet pre").innerText()).trim(),
      full.trim(),
    );
    await page
      .getByText("区间加与 GCD · 直接操作差分", { exact: true })
      .click();
    await page.locator(".paper [data-recipe]").click();
    const direct = await page.evaluate(() => navigator.clipboard.readText());
    assert(
      direct.includes("cp::SegTree<M>") &&
        !direct.includes("class RangeAddGCD"),
    );
    await page.evaluate(() => (location.hash = "range_tree"));
    await page.locator('.paper a[href="#solution/dynamic_segtree_2d"]').click();
    await page.waitForSelector("#snippet [data-solution]");
    assert(await page.evaluate(() => current.id === "dynamic_segtree_2d"));
    await page.setViewportSize({ width: 2560, height: 1440 });
    await page.locator('nav a[href="#library"]').click();
    await page.locator('[data-inspect="range_add_gcd"]').click();
    assert(
      (await page.locator("#bench pre").innerText()).includes(
        "cp::RangeAddGCD",
      ),
    );
    await page.locator('nav a[href="#templates"]').click();
    await page.waitForSelector(".filelist");
    for (const [width, height] of [
      [5120, 2880],
      [2560, 1440],
      [1920, 1080],
      [1440, 900],
      [390, 844],
    ]) {
      await page.setViewportSize({ width, height });
      const metrics = await page.evaluate(() => {
        const rect = (s) => document.querySelector(s).getBoundingClientRect();
        return {
          width: document.documentElement.scrollWidth,
          panel: rect("#bench").width,
          left: rect("#bench").left,
          end: rect(".filelist").right,
          height: rect(".file-row [data-quick]").height,
        };
      });
      assert(metrics.width <= width);
      if (width >= 1440) {
        assert(metrics.left >= metrics.end && metrics.height < width * 0.04);
        if (width >= 2560) assert(metrics.panel > width * 0.47);
      }
    }
    await page.setViewportSize({ width: 2560, height: 1440 });
    for (const k of ["主模板", "组合", "规则"]) {
      await page.locator(`[data-kind="${k}"]`).click();
      assert.equal(
        await page.locator(".file-row").count(),
        items.filter((t) => (t.kind ?? "主模板") === k).length,
      );
    }
    await search.fill("segtree");
    const fileId = () =>
      page
        .locator(".file-row [aria-current=true]")
        .getAttribute("data-inspect");
    const prev = await fileId();
    await search.press("ArrowDown");
    assert.notEqual(await fileId(), prev);
    await search.press("ArrowUp");
    assert.equal(await fileId(), prev);
    await search.fill("range_add_gcd");
    await page.locator('[data-pick="range_add_gcd"]').check();
    await search.fill("max_subarray");
    await page.locator('[data-pick="max_subarray"]').check();
    await page.locator('[data-export="copy"]').click();
    const merged = await page.evaluate(() => navigator.clipboard.readText());
    assert.equal(merged.match(/struct segtree \{/g)?.length, 1);
    assert(
      merged.includes("class RangeAddGCD") &&
        merged.includes("class MaxSubarray"),
    );
    const code = page.locator("#bench pre");
    const top = await code.evaluate((pre) => (pre.scrollTop = 180));
    await search.fill("unmatched___template_999999");
    assert(await page.locator('[data-bench="source"]').isDisabled());
    assert.equal(await code.evaluate((pre) => pre.scrollTop), top);
    await search.fill("treap");
    assert(await page.locator('[data-bench="source"]').isEnabled());
    assert.equal(await code.evaluate((pre) => pre.scrollTop), top);
    assert.equal(await code.textContent(), merged);
    const waiting = page.waitForEvent("download");
    await page.locator('[data-export="file"]').click();
    const downloaded = await waiting;
    assert.equal(downloaded.suggestedFilename(), "cp_bundle.hpp");
    assert.equal(
      require("node:fs").readFileSync(await downloaded.path(), "utf8"),
      "#pragma once\n" + merged,
    );
    await page.locator('[data-bench="sample"]').click();
    await search.fill("no_such_header");
    assert.equal(await code.textContent(), merged);
    await search.fill("treap");
    assert.equal(
      await page.locator('[data-bench="sample"]').getAttribute("aria-pressed"),
      "true",
    );
    assert((await code.textContent()).includes("int main()"));
    const fileBeforeIME = await fileId();
    await search.dispatchEvent("keydown", {
      key: "ArrowDown",
      isComposing: true,
    });
    assert.equal(await fileId(), fileBeforeIME);
    await page.reload();
    await page.waitForSelector('[data-remove="range_add_gcd"]');
    await page.locator('[data-remove="range_add_gcd"]').click();
    await page.locator('[data-remove="max_subarray"]').click();
    assert(await page.locator('[data-bench="merge"]').isDisabled());
    await page.locator('.file-row [data-inspect="range_add_gcd"]').click();
    await page.locator('[data-bench="sample"]').click();
    assert(
      (await page.locator("#bench pre").innerText()).includes("int main()"),
    );
    await page.locator('.file-row [data-quick="range_add_gcd"]').click();
    const header = await page.evaluate(() => navigator.clipboard.readText());
    assert(
      !header.includes("int main()") && header.includes("class RangeAddGCD"),
    );
    await page.locator('nav a[href="#road"]').click();
    await page.waitForSelector(".task");
    const rows = page.locator(".stage:has(.task)").first().locator(".row");
    assert.equal(
      (await rows.nth(0).boundingBox()).y,
      (await rows.nth(1).boundingBox()).y,
    );
    await page.evaluate(() => {
      localStorage.setItem(
        "cpds.picked",
        JSON.stringify(["doubling", "binary_lifting", "persistent_sequence"]),
      );
      localStorage.setItem("cpds.saved", JSON.stringify(["fenwick_monoid"]));
      localStorage.setItem(
        "cpds.done",
        JSON.stringify(["persistent_dynamic_segtree"]),
      );
    });
    await page.reload();
    assert.deepEqual(await page.evaluate(() => [...picked]), [
      "binary_lifting",
      "treap",
    ]);
    assert(
      await page.evaluate(
        () => saved.has("fenwick") && done.has("persistent_lazy_segtree"),
      ),
    );
    await page.evaluate(() => (location.hash = "solution/doubling_cf702e"));
    await page.waitForSelector(".solution");
    assert((await page.locator(".solution").innerText()).includes("702E"));
    assert.deepEqual(errors, []);
    console.log("UI passed");
  } finally {
    await browser.close();
  }
})();
