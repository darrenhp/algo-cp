// Supply Playwright via NODE_PATH or install locally. Start the static server first.
const { chromium } = require("playwright");
const assert = require("node:assert/strict");
const url = process.argv[2] || "http://127.0.0.1:8765/";
(async () => {
  const browser = await chromium.launch();
  try {
    const errors = [];
    for (const [width, height, dpr = 1] of [
      [375, 812],
      [900, 720],
      [1280, 800],
      [1550, 740],
      [1920, 1080],
      [2560, 1440, 2],
      [2880, 1620],
      [3840, 2160],
      [5120, 2880],
    ]) {
      const page = await browser.newPage({
        viewport: { width, height },
        deviceScaleFactor: dpr,
      });
      page.on("pageerror", (e) => errors.push(e.message));
      page.setDefaultTimeout(12000);
      await page.goto(url + "#library");
      const id = await page.evaluate(
        () => entries.find((e) => e.task === "CF:1175G").id,
      );
      await page.locator('a[data-id="' + id + '"]').click();
      await page.waitForSelector("#copy:enabled");
      const box = async (s) => page.locator(s).boundingBox();
      const [main, header, guide, src] = await Promise.all(
        ["main", "header", ".guide", "#src"].map(box),
      );
      assert.equal(header.y, 0);
      assert.equal(await page.locator("dialog, #catalog:visible").count(), 0);
      assert.equal(
        await page.locator(".toc [aria-current]").getAttribute("href"),
        "#library/" + id,
      );
      assert(
        await page.evaluate(
          () => document.documentElement.scrollWidth <= innerWidth,
        ),
        width,
      );
      assert(
        (await page.title()) ===
          (await page.innerText("article h2")) + " · CP DP",
      );
      if (width >= 1550) {
        assert(main.width >= width * 0.74, width);
        assert(
          src.x >= guide.x + guide.width && src.y < guide.y + guide.height,
          width,
        );
        await page.locator("#src").evaluate((el) => (el.scrollTop = 120));
        assert(await page.locator("#src").evaluate((el) => el.scrollTop > 0));
        assert.equal(
          await page.locator(".guide").evaluate((el) => el.scrollTop),
          0,
        );
      } else assert(src.y >= guide.y + guide.height, width);
      await page.click("#back");
      await page.waitForSelector("#catalog:visible");
      assert(await page.evaluate(() => scrollY > 0), width);
      if (width === 375 || width === 5120) {
        const offset = await page.evaluate(() => scrollY);
        await page.locator('a[data-id="' + id + '"]').click();
        await page.click(".toc div a:not([aria-current])");
        await page.waitForFunction(
          (id) => !location.hash.endsWith("/" + id),
          id,
        );
        await page.goBack();
        await page.waitForSelector("#copy:enabled");
        await page.goBack();
        await page.waitForSelector("#catalog:visible");
        assert.equal(await page.evaluate(() => scrollY), offset);
        await page.goto(url + "#library/" + id);
        await page.reload();
        await page.waitForSelector("#copy:enabled");
        await page.click("#back");
      }
      for (const route of [
        "library",
        "road",
        "practice",
        "code",
        "lab",
        "wqs",
        "fit",
      ]) {
        await page.evaluate((route) => (location.hash = route), route);
        await page.waitForFunction((route) => page === route, route);
        assert(
          await page.evaluate(
            () => document.documentElement.scrollWidth <= innerWidth,
          ),
          width + " " + route,
        );
      }
      if (width === 375 || width === 2560) {
        await page.click("#fit-next");
        assert.equal(await page.inputValue("#fit-step"), "5");
        await page.fill("#fit-data", "-3");
        await page.waitForSelector("#fit-error:visible");
        await page.click("#fit-unit");
        assert.equal(await page.innerText("#fit-table tr:last-child td"), "-3");
        await page.click("#fit-reset");
        await page.click('a[href="#practice"]');
        await page.click("#draw");
        await page.click("#drawn [data-id]");
        await page.waitForSelector("#next-hint");
        assert.equal(await page.locator("article #src").count(), 0);
        await page.click("#next-hint");
        assert.equal(await page.locator("article h3").count(), 2);
        await page.click("#full-hint");
        await page.waitForSelector("#mark");
        await page.click("#back");
        await page.waitForSelector("#catalog:visible");
        await page.selectOption('[data-task="CF:1175G"]', "editorial");
        await page.reload();
        await page.selectOption(".tools select", "review");
        assert.equal(await page.locator(".practice-row").count(), 1);
        const dl = page.waitForEvent("download");
        await page.click("#export-progress");
        const file = await (await dl).path();
        await page.selectOption('[data-task="CF:1175G"]', "new");
        assert.equal(await page.locator(".practice-row").count(), 0);
        await page.setInputFiles("#progress-file", file);
        await page.waitForSelector('[data-task="CF:1175G"]');
        assert.equal(
          await page.inputValue('[data-task="CF:1175G"]'),
          "editorial",
        );
      }
      if (width === 375 || width === 2560 || width === 5120) {
        await page.evaluate(() => (location.hash = "code"));
        await page.fill("#api-search", "CF 650D");
        assert.equal(
          await page.innerText("#apis .card:visible h3"),
          "独立单点替换后的 LIS",
        );
        await page.click("#apis .card:visible");
        await page.waitForSelector("#copy:enabled");
        assert.equal(
          await page.innerText("article h2"),
          "独立单点替换后的 LIS",
        );
        await page.click("#back");
        await page.waitForSelector("#api-search:visible");
        assert.equal(await page.inputValue("#api-search"), "CF 650D");
        await page.click(".program-card:visible");
        await page.waitForSelector("#bundleFile:enabled");
        const preview = await box(".bundle-preview"),
          choices = await box(".bundle-choices");
        if (width >= 1550) assert(preview.x >= choices.x + choices.width);
        assert(
          await page.evaluate(
            () => document.documentElement.scrollWidth <= innerWidth,
          ),
        );
        await page.click('[data-recipe="cf4d"]');
        await page.waitForFunction(() =>
          document
            .querySelector("#combined")
            .textContent.startsWith("// C++23"),
        );
        assert.match(await page.innerText("#summary"), /C\+\+23/);
        await page.fill("#pick-filter", "CF:568E");
        assert.equal(await page.locator("[data-recipe]:visible").count(), 1);
        await page.click('[data-recipe="cf568e"]');
        await page.waitForSelector("#bundleFile:enabled");
        await page.waitForFunction(() =>
          document
            .querySelector("#combined")
            .textContent.includes("cp::fill_lis("),
        );
        assert.match(await page.innerText("#summary"), /C\+\+17/);
        const pending = page.waitForEvent("download");
        await page.click("#bundleFile");
        assert.equal((await pending).suggestedFilename(), "cf568e.cpp");
        await page.fill("#pick-filter", "hld");
        await page.waitForSelector(
          '.foreign input[value="graph/tree/hld"]:visible',
        );
        assert.equal(await page.isChecked('input[value="fill_lis"]'), true);
      }
      console.log("layout passed", width, height, dpr);
      await page.close();
    }
    assert.deepEqual(errors, []);
  } finally {
    await browser.close();
  }
})();
