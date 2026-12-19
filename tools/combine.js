#!/usr/bin/env node
// Reuse the same merge logic as the browser. Only read registered headers.
const { readFileSync } = require("node:fs");
const { join } = require("node:path");
const { combineHeaders, api } = require("../web/bundle.js");
const args = process.argv.slice(2);
const names = args
  .filter((x) => x !== "--comments")
  .map((x) => x.replace(/\.hpp$/, ""));
if (!names.length || names.some((name) => !Object.hasOwn(api, name))) {
  console.error(
    "node tools/combine.js [--comments] <module> ...\n" +
      Object.keys(api).sort().join(" "),
  );
  process.exit(names[0] === "--help" ? 0 : 1);
}
const sources = names.map((name) =>
  readFileSync(join(__dirname, "..", "snippets", name + ".hpp"), "utf8"),
);
const { code } = combineHeaders(sources, !args.includes("--comments"));
process.stdout.write("#pragma once\n" + code);
