#!/usr/bin/env node
const { readFileSync } = require("node:fs");
const { join } = require("node:path");
const { api } = require("../web/bundle.js");
const {
  locate,
  build,
  recipes,
  sharedNames,
} = require("../web/shared.js");

function readOther(name) {
  const {repo,path} = locate(name);
  return readFileSync(join(__dirname,"../../../include",repo,path),"utf8");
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
      readFileSync(join(__dirname, "../../../include/dp", name + ".hpp"), "utf8"),
    readOther,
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
