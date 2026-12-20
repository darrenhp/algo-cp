// Compile exactly the source produced by the browser, without a DOM.
const fs=require('node:fs')
const vm=require('node:vm')
const assert=require('node:assert/strict')
const {execFileSync}=require('node:child_process')
const read=file=>fs.readFileSync('dist/'+file,'utf8')
const {files,bundle,topics}=JSON.parse(read('data.js').slice('const data='.length))
const units=JSON.parse(read(bundle.split('?')[0]))
const source=vm.runInNewContext(read('bundle.js')+'\nbundleSource')
const all=Object.keys(files).reverse()
for(const id of all){
    const s=source(files,units,[id])
    assert(!s.includes('#include "'))
    assert.equal((s.match(/^#define CP_COMB_/gm)||[]).length,files[id].deps.length+1)
}
for(const ids of [['multivariate','modint','holonomic','fps'],all]){
    const s=source(files,units,ids)
    const defs=s.match(/^#define CP_COMB_.*$/gm)
    const includes=s.match(/^#include .*$/gm)
    assert.equal(new Set(defs).size,defs.length)
    assert.equal(new Set(includes).size,includes.length)
    const calls=topics.filter(t=>ids.includes(t.file)).map(t=>'assert(('+t.example+'));')
    const path=process.argv[2]
    execFileSync(process.env.CXX||'c++',['-std=c++23','-x','c++','-','-o',path],
        {input:s+'\nusing namespace cp;\nint main(){\n'+calls.join('\n')+'\n}',stdio:['pipe','inherit','inherit']})
    execFileSync(path)
}
console.log(all.length,'headers passed bundle tests')
