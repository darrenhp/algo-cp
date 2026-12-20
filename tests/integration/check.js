// Explicit integration suite. Reads pinned files from sibling Git repos or GitHub.
const { execFileSync } = require("node:child_process");
const fs = require("node:fs");
const path = require("node:path");
const os = require("node:os");
const assert = require("node:assert/strict");
const { sharedNames, recipes, standardFor } = require("../../web/shared.js");
const { api } = require("../../web/bundle.js");
const dir = fs.mkdtempSync(path.join(os.tmpdir(), "dp-shared-"));
const cxx = process.env.CXX || "c++";
const pack = (...args) =>
  execFileSync(
    process.execPath,
    [path.join(__dirname, "../../tools/combine.js"), ...args],
    { encoding: "utf8" },
  );
const run = (file, input = "", standard = 17) => {
  const exe = path.join(dir, "check");
  execFileSync(cxx, [
    "-std=c++" + standard,
    "-I" + dir,
    "-O2",
    file,
    "-o",
    exe,
  ]);
  return execFileSync(exe, { input, encoding: "utf8" }).trim();
};
try {
  for (const [key, r] of Object.entries(recipes)) {
    const file = path.join(dir, key + ".cpp");
    fs.writeFileSync(file, pack("--recipe", key));
    const standard = standardFor(r.names, r);
    assert(fs.readFileSync(file, "utf8").startsWith("// C++" + standard));
    assert.equal(run(file, r.input, standard), r.out);
    if (key === "abc032d") {
      const check = (item, cap, expected) => {
        const input = "31 " + cap + "\n" + (item + "\n").repeat(31);
        assert.equal(
          execFileSync(path.join(dir, "check"), {
            input,
            encoding: "utf8",
          }).trim(),
          expected,
        );
      };
      check("1000000000 1", 20, "20000000000");
      check("1000 1000000", 12000000, "12000");
    }
    console.log(key, "passed");
  }
  fs.writeFileSync(
    path.join(dir, "offline.hpp"),
    pack(...recipes.offline.names),
  );
  console.log(run(path.join(__dirname, "offline.cpp")));
  function modelsHeader(name, models) {
    const solvers = models.map(({ main }) => {
      const i = main.indexOf("int main()");
      assert(i > 0);
      return main.slice(0, i);
    });
    fs.writeFileSync(
      path.join(dir, name),
      [pack(...models.flatMap((r) => r.names)), ...solvers].join("\n"),
    );
  }
  modelsHeader("envelopes.hpp", [
    recipes.cf311b,
    recipes.cf660f,
    recipes.cf1279f,
  ]);
  console.log(run(path.join(__dirname, "envelopes.cpp")));
  modelsHeader("prefix.hpp", [recipes.dpq, recipes.cf960f]);
  console.log(run(path.join(__dirname, "prefix.cpp"), "", 23));
  const trees = pack(...recipes.cf932f.names, ...recipes.cf613d.names);
  assert(trees.includes("#define CPG_HLD"));
  assert(!trees.includes("#define CPG_TREE_RANGES"));
  fs.writeFileSync(path.join(dir, "trees.hpp"), trees);
  console.log(run(path.join(__dirname, "trees.cpp")));
  const dynamic = pack(...recipes.cf1609e.names, ...recipes.cf1252k.names);
  fs.writeFileSync(path.join(dir, "dynamic.hpp"), dynamic);
  console.log(run(path.join(__dirname, "dynamic.cpp"), "", 20));
  for (const standard of [17, 20, 23]) {
    const available = (n) => standardFor([n]) <= standard;
    const deps = sharedNames.filter(available);
    const local = Object.keys(api).filter(available);
    const merged = pack(...local, ...deps, ...deps.slice().reverse());
    assert(merged.includes("// C++" + standard));
    assert.equal(merged.match(/^#define CP_COMB_MODINT_HPP/gm).length, 1);
    assert.equal(merged.match(/^#define CPG_TREE_INPUT/gm).length, 1);
    const header = path.join(dir, "all.hpp");
    fs.writeFileSync(header, merged);
    execFileSync(cxx, [
      "-std=c++" + standard,
      "-fsyntax-only",
      "-x",
      "c++-header",
      header,
    ]);
    console.log(
      "C++" + standard,
      deps.length,
      "external modules +",
      local.length,
      "local modules passed",
    );
  }
} finally {
  fs.rmSync(dir, { recursive: true, force: true });
}
