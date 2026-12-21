const { chromium } = require("playwright-core"),
  assert = require("node:assert"),
  fs = require("node:fs");
(async () => {
  const b = await chromium.launch({ channel: "chrome" });
  try {
    const p = await b.newPage();
    p.setDefaultTimeout(10000);
    const errors = [];
    p.on("pageerror", (e) => errors.push(String(e)));
    await p.addInitScript(() =>
      Object.defineProperty(navigator, "clipboard", {
        value: { writeText: async (text) => (window.copied = text) },
      }),
    );
    const base =
      process.argv[2] || "file://" + process.cwd() + "/docs/index.html";
    await p.goto(base);
    const items = await p.evaluate(() => catalog);
    assert.equal(
      items.length,
      fs.readFileSync("web/catalog.txt", "utf8").trim().split("\n").length,
    );
    assert.equal(
      items.filter((x) => x.solution).length,
      Object.keys(require("./solutions/problems.json")).length,
    );
    for (const width of [360, 390, 820, 1280, 1920, 2560, 3440, 5120]) {
      await p.setViewportSize({
        width,
        height: Math.round(width < 820 ? 840 : (width * 2160) / 5120),
      });
      await p.goto(base + "#library");
      await p.waitForSelector(".entry");
      for (const mode of ["home", "page"]) {
        if (mode === "page") {
          await p.goto(base + "#map/8");
          await p.waitForSelector(".paper");
        }
        let dims = await p.evaluate(() => [
          document.documentElement.scrollWidth,
          innerWidth,
          document.querySelector("body").getBoundingClientRect().width,
        ]);
        console.log(mode, width, dims);
        assert(dims[0] <= dims[1] + 1);
      }
    }
    await p.goto(base + "#library");
    for (const [query, key] of [
      ["KM", "kuhn_munkres"],
      ["Kuhn-Munkres", "kuhn_munkres"],
      ["带权二分图", "weighted_bipartite_matching"],
      ["CF786B", "segment_edge_shortest_path"],
      ["cp::HLD::rooted_subtree()", "hld"],
      ["LazyHLD rooted_subtree", "lazy_hld"],
      ["染色数 2800", "chromatic_number"],
    ]) {
      await p.fill("input[type=search]", query);
      const matches = await p.locator(".entry code").allTextContents();
      assert(matches.includes(key + ".hpp"), query);
    }
    await p.goto(base + "#kuhn_munkres");
    await p.waitForSelector("#km-results");
    for (const width of [360, 1280, 5120]) {
      await p.setViewportSize({ width, height: width === 360 ? 820 : 1080 });
      for (const [value, count, weight] of [
        ["-5", 1, 10],
        ["0", 1, 10],
        ["4", 2, 14],
        ["missing", 1, 10],
      ]) {
        await p.selectOption("#km-weight", value);
        for (const isolated of [false, true]) {
          await p.setChecked("#km-isolated", isolated);
          const full = value !== "missing" && !isolated;
          const total = value === "missing" ? 10 : 10 + Number(value);
          assert.deepEqual(await p.locator("#km-results td").allTextContents(), [
            String(count), String(weight),
            full ? "2" : "无解", full ? String(total) : "nullopt",
            value === "missing" ? "1" : "2", String(total),
          ]);
          assert(await p.locator(".km-demo").evaluate((el) =>
            el.scrollWidth <= el.clientWidth + 1 &&
            document.documentElement.scrollWidth <= innerWidth + 1));
        }
      }
    }
    await p.goto(base + "#library");
    await p.waitForSelector(".entry");
    await p.fill("input[type=search]", "LCT");
    assert((await p.locator(".entry").count()) > 0);
    await p.click(".entry a >> nth=0");
    await p.click("[data-master]");
    await p.click(".paper .fav");
    await p.click("[data-solved] >> nth=0");
    await p.reload();
    assert(await p.isChecked("[data-solved] >> nth=0"));
    await p.click("[data-mode=source]");
    await p.click("#theme");
    await p.click(".back");
    await p.click('nav [href="#road"]');
    await p.click("[data-pending]");
    assert.equal(await p.locator("[data-done]").count(), items.length - 1);
    await p.click("#setup");
    await p.waitForSelector("dialog[open]");
    await p.keyboard.press("Escape");
    for (const x of items) {
      await p.evaluate((id) => (location.hash = id), x.id);
      await p.waitForSelector('[data-download="' + x.id + '"]');
      assert(
        (await p.locator(".api .sequence").innerText()).includes(x.api.entry),
      );
      const footprint = p.locator("[data-footprint]");
      assert((await footprint.innerText()).includes(x.code.trimEnd().split("\n").length + " 行"));
      assert.equal(await footprint.locator("a").count(), x.dependencies.length);
      if (x.id === "graph") {
        await footprint.locator("summary").click();
        assert(await footprint.locator("a").first().isVisible());
        await footprint.locator("summary").click();
      }
      const reuse = await p.locator("[data-reuse]").innerText();
      assert(reuse.length > 0);
      if (x.api.reset) assert.equal(reuse, x.api.reset + ";");
      await p.click("#snippet [data-copy]");
      assert(
        (await p.evaluate(() => window.copied)) ===
          fs.readFileSync(x.path, "utf8"),
      );
      await p.click("#snippet [data-run]");
      assert(
        (await p.evaluate(() => window.copied)) ===
          x.code +
            "\nint main() {\n    " +
            x.example.split("\n").join("\n    ") +
            "\n}\n",
      );
      assert((await p.locator(".paper .exercises a").count()) > 0);
      if (x.solution) {
        await p.click("[data-reveal]");
        await p.click("[data-solution]");
        const body = fs
          .readFileSync("tests/solutions/" + x.id + ".cpp", "utf8")
          .split("\n")
          .slice(1)
          .join("\n");
        assert.equal(
          (await p.evaluate(() => window.copied)) ===
            fs.readFileSync(x.path, "utf8") + "\n" + body,
          true,
        );
        await p.setViewportSize({ width: 360, height: 820 });
        assert(
          await p.evaluate(() => document.documentElement.scrollWidth <= 361),
        );
        await p.setViewportSize({ width: 5120, height: 2160 });
      }
    }
    assert.deepEqual(errors, []);
    console.log("verified");
  } finally {
    await b.close();
  }
})();
