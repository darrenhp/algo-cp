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
      await page.locator('button[data-id="' + id + '"]').click();
      await page.waitForSelector("#copy:enabled");
      const box = async (s) => page.locator(s).boundingBox();
      const [main, dialog, guide, src] = await Promise.all(
        ["main", "dialog", ".guide", "#src"].map(box),
      );
      assert(dialog.y >= 0 && dialog.y + dialog.height <= height, width);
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
      await page.click("#close");
      for (const route of [
        "library",
        "road",
        "practice",
        "code",
        "lab",
        "wqs",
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
      console.log("layout passed", width, height, dpr);
      await page.close();
    }
    assert.deepEqual(errors, []);
  } finally {
    await browser.close();
  }
})();
