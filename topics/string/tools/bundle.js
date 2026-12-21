const fs = require("node:fs");
const path = require("node:path");
const { modulesCP, partPath, bundle, fullSAM } = require("../bundler.js");
const root = path.resolve(__dirname, "..");
const load = key => fs.readFileSync(path.join(root, "../../include/string", partPath(key).replace(/^snippets\//, "")), "utf8");
async function main(args) {
  const compact = args.includes("--compact");
  const names = args.filter(x => x !== "--compact");
  if (names[0] === "--write-sam" || names[0] === "--check") {
    const file = path.join(root, "../../include/string/sam.hpp");
    const code = await fullSAM(load);
    if (names[0] === "--write-sam") fs.writeFileSync(file, code);
    else if (fs.readFileSync(file, "utf8") !== code) throw Error("请运行 node tools/bundle.js --write-sam");
    return;
  }
  if (names[0] === "--dir" && names[1]) {
    const dir = path.resolve(names[1]);
    if (fs.existsSync(dir) && fs.readdirSync(dir).length) throw Error("请选择空目录，避免覆盖已有模板");
    fs.mkdirSync(dir, {recursive: true});
    const keys = Object.keys(modulesCP).concat(fs.readdirSync(path.join(root,"../../include/string"))
      .filter(f => f.endsWith(".hpp")).map(f => f.slice(0, -4)));
    for (const key of keys) fs.writeFileSync(path.join(dir, key+".hpp"), await bundle([key], load, compact));
    return;
  }
  if (!names.length) throw Error("用法: node tools/bundle.js sam_core link_tree [--compact] 或 --dir 输出目录");
  process.stdout.write(await bundle(names, load, compact));
}
main(process.argv.slice(2)).catch(e => { console.error(e.message); process.exitCode = 1; });
