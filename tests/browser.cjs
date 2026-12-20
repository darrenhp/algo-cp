const { chromium } = require("playwright");
const assert = require("node:assert/strict");
const { pathToFileURL } = require("node:url");
const { resolve } = require("node:path");
const { execFileSync } = require("node:child_process");
(async () => {
  const b = await chromium.launch();
  try {
    const p = await b.newPage();
    p.setDefaultTimeout(4000);
    const errors = [];
    p.on("pageerror", (e) => errors.push(e.message));
    await p.goto(pathToFileURL(resolve("index.html")).href);
    const click = (s) => p.locator(s).first().click();
    const go = async (path) => {
      await p.evaluate((path) => (location.hash = path), path);
      await p.waitForFunction((path) => location.hash === "#" + path, path);
      await p.evaluate(() => new Promise((r) => setTimeout(r, 15)));
    };
    await p.fill("input[type=search]", "Garsia");
    assert.equal(await p.locator(".lesson").count(), 1);
    await click(".lesson");
    await click(".check");
    await click(".crumb a");
    assert.equal(await p.inputValue("input[type=search]"), "Garsia");
    await p.reload();
    assert.equal(await p.locator(".checked").count(), 1);
    await click('a[href="#practice"]');
    await click('[href^="#hint/"]');
    await click("summary");
    await click('article a[href^="#read/"]');
    await p.waitForSelector("pre");
    await go("code");
    await p
      .locator("[data-pick]")
      .evaluateAll((nodes) => nodes.forEach((n) => n.click()));
    await click("#bundle");
    const merged = await p.locator("dialog pre").textContent();
    execFileSync(
      process.env.CXX || "c++",
      ["-std=c++23", "-x", "c++", "-fsyntax-only", "-"],
      { input: merged.replace("#pragma once", "") },
    );
    await click("#close");
    for (const key of [
      "valley",
      "snow",
      "merge",
      "trade",
      "fuel",
      "bits",
      "color",
    ]) {
      await go("lab/" + key);
      await click("#next");
      await click("#prev");
      await click("#last");
      assert(await p.isDisabled("#next"));
    }
    for (const [key, expected] of [
      ["fuel", "累计花费 18"],
      ["bits", "AND 为 5"],
      ["color", "最大权值 7"],
    ]) {
      await go("lab/" + key);
      await click("#last");
      assert((await p.textContent("#frame strong")).includes(expected));
    }
    await go("theory");
    assert.equal(await p.locator("details").count(), 9);
    await go("lab/valley");
    await click("#last");
    assert.equal(await p.textContent("#frame strong"), "1 · 3 · 13");
    await p.setViewportSize({ width: 375, height: 810 });
    for (const route of [
      "library",
      "practice",
      "guide",
      "theory",
      "lab/fuel",
      "lab/color",
      "lab/bits",
      "code",
      "lab/valley",
      ...(await p.evaluate(() => lessons.map((x) => "read/" + x.id))),
    ]) {
      await go(route);
      assert(
        await p.evaluate(
          () => document.documentElement.scrollWidth <= innerWidth,
        ),
        route,
      );
    }
    assert.deepEqual(errors, []);
    console.log("Browser checks passed");
  } finally {
    await b.close();
  }
})();
