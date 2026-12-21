#!/usr/bin/env node
const { readFileSync } = require("node:fs");
const { join } = require("node:path");
const { execFileSync } = require("node:child_process");
const { combineHeaders, api } = require("../web/bundle.js");
const {
  locate,
  online,
  build,
  recipes,
  sharedNames,
} = require("../web/shared.js");

function readOther(name) {
  const { repo, path, ref, local } = locate(name);
  if (local) return readFileSync(join(__dirname, "../..", repo, path), "utf8");
  // The imported histories contain the exact commits pinned by shared.js.
  const dir = join(__dirname, "../../..");
  try {
    return execFileSync("git", ["-C", dir, "show", ref + ":" + path], {
      encoding: "utf8",
      stdio: ["ignore", "pipe", "pipe"],
    });
  } catch {
    if (process.env.CP_OFFLINE === "1")
      throw Error("本地缺少 " + name + " @ " + ref);
    return online(name);
  }
}
async function main(args) {
  const recipeIndex = args.indexOf("--recipe");
  let example;
  if (recipeIndex !== -1) {
    const key = args[recipeIndex + 1];
    if (!Object.hasOwn(recipes, key))
      throw Error("可用示例 " + Object.keys(recipes).join(" "));
    example = recipes[key];
    args.splice(recipeIndex, 2);
  }
  const names = [
    ...(example?.names || []),
    ...args
      .filter((x) => x !== "--comments")
      .map((x) => x.replace(/\.hpp$/, "")),
  ];
  if (
    !names.length ||
    names.some((n) => !Object.hasOwn(api, n) && !sharedNames.includes(n))
  ) {
    console.error(
      "node tools/combine.js [--comments] [--recipe NAME] [module ...]\n" +
        "示例 " +
        Object.keys(recipes).join(" ") +
        "\n" +
        [...Object.keys(api), ...sharedNames].sort().join(" "),
    );
    process.exitCode = names[0] === "--help" ? 0 : 1;
    return;
  }
  const { code, standard } = await build(
    names,
    !args.includes("--comments"),
    (name) =>
      readFileSync(join(__dirname, "..", "snippets", name + ".hpp"), "utf8"),
    readOther,
    combineHeaders,
    example,
  );
  process.stdout.write(
    (example ? "" : "#pragma once\n") +
      "// C++" +
      standard +
      "\n" +
      code +
      (example ? "\n" + example.main + "\n" : ""),
  );
}
main(process.argv.slice(2)).catch((err) => {
  console.error(err.message);
  process.exitCode = 1;
});
