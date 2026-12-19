import { readFileSync, writeFileSync, mkdirSync, cpSync, readdirSync, rmSync } from 'node:fs'
import { execFileSync } from 'node:child_process'
import katex from 'katex'
import hljs from 'highlight.js/lib/core'
import cpp from 'highlight.js/lib/languages/cpp'
hljs.registerLanguage('cpp',cpp)
const read = path => readFileSync(path,'utf8')
const write = writeFileSync
const math = tex => katex.renderToString(tex,{output:'htmlAndMathml'})
const highlight = code => hljs.highlight(code,{language:'cpp'}).value
const files = {}
mkdirSync('snippets',{recursive:true})
rmSync('dist',{recursive:true,force:true})
mkdirSync('dist')
const headers=new Map()
for(const name of readdirSync('include').filter(n=>n.endsWith('.hpp')).sort())
    headers.set(name.slice(0,-4),read('include/'+name).replace('#pragma once\n',''))
for(const [id,src] of headers){
    const emitted=new Set(), visiting=new Set()
    function expand(dep){
        if(visiting.has(dep)) throw Error('Cyclic header dependency: '+[...visiting,dep].join(' -> '))
        if(!headers.has(dep)) throw Error('Missing header: '+dep+'.hpp')
        if(emitted.has(dep)) return ''
        visiting.add(dep)
        const body=headers.get(dep).replace(/^#include "([a-z0-9_]+)\.hpp"\n/gm,(_,child)=>expand(child))
        visiting.delete(dep)
        emitted.add(dep)
        const guard='CP_COMB_'+dep.toUpperCase()+'_HPP'
        return '#ifndef '+guard+'\n#define '+guard+'\n'+body+'#endif\n'
    }
    const code=expand(id)
    const deps=[...emitted].filter(x=>x!==id)
    const names=[...new Set(src.match(/[A-Za-z_]\w*/g))]
    files[id]={code,src:highlight(src),deps,names}
    write('snippets/'+id+'.hpp',code)
}
const groups = [], topics = []
let checks = Object.keys(files).map(id=>'#include "../snippets/'+id+'.hpp"').join('\n')+'\nusing namespace comb;\nint main(){\n'
let group
for(const line of [read('web/topics.txt'),read('web/extended.txt')].map(s=>s.trim()).join('\n').split('\n')){
    if(line.startsWith('# ')){const name=line.slice(2);if(!groups.includes(name)) groups.push(name);group=groups.indexOf(name);continue}
    const [id,file,title,level,time,problem,idea,formula,proof,limit,example,result,tags] = line.split('|')
    if(!tags || !files[file] || topics.some(t=>t.id===id)) throw Error(line)
    topics.push({id,file,title,level:+level,time:math(time),problem,idea,formula:math(formula),proof,limit,example,result,tags,group})
    checks+='    assert(('+example+'));\n'
}
for(const id of headers.keys()) if(!topics.some(t=>t.file===id)) throw Error('Missing tutorial for '+id)
write('tests/examples.cpp',checks+'}\n')
const icons={}
for(const i of 'layers library-big book-open route moon sun search bookmark menu x network chart-spline blocks braces triangle hash sigma boxes binary shuffle grid-2x2 copy check chevron-down chevron-right download folder file-code-2 code-xml panel-left list-filter external-link corner-down-left star'.split(' ')){
    icons[i]=read('node_modules/lucide-static/icons/'+i+'.svg').replace(/<!--.*?-->/gs,'')
}
const rows = file => read('web/'+file+'.txt').trim().split('\n').map(l=>l.split('|'))
function refs(ids){
    for(const id of ids.split(' ')) if(!topics.some(t=>t.id===id)) throw Error('Unknown topic '+id)
    return ids.split(' ')
}
const problems=rows('problems').map(([site,id,name,links,hint,cases])=>
    ({site,id,name,links:refs(links),hint,cases:Number(cases||0)}))
const models=rows('models').map(([title,method,question,first,next,trap,links])=>
    ({title,method,question,first,next,trap,links:refs(links)}))
for(const [key,family,challenge,answer] of rows('thinking')){
    if(!models[key] || models[key].challenge || !answer) throw Error('Invalid case '+key)
    Object.assign(models[key],{family,challenge,answer})
}
if(models.some(m=>!m.challenge)) throw Error('Missing case exercise')
mkdirSync('dist/examples')
for(const {model,file,format,input,output} of JSON.parse(read('examples/cases.json'))){
    const src=read('examples/'+file+'.cpp')
    const header=src.match(/^#include "([a-z0-9_]+)\.hpp"/)
    if(!header || !files[header[1]] || !models[model] || models[model].demo) throw Error('Invalid example '+file)
    const body=src.slice(header[0].length)
    write('dist/examples/'+file+'.cpp',files[header[1]].code+body)
    models[model].demo={file,format,input,output,header:header[1],body,source:highlight(src)}
}
if(models.some(m=>!m.demo)) throw Error("Missing case program")
const decisions=rows('decisions').map(([family,signal,baseline,method,trap,ids,model],i)=>{
    if(!models[model] || !trap || !baseline || !method) throw Error('Invalid decision '+i)
    return {family,signal,baseline,method,trap,links:refs(ids),model:Number(model)}
})
for(const t of topics) if(!decisions.some(d=>d.links.includes(t.id))) throw Error('No decision for '+t.id)
const identities=rows('identities').map(([signal,id,formula,note])=>
    ({signal,id:refs(id)[0],formula:math(formula),note}))
write('dist/data.js','const data='+JSON.stringify({groups,topics,files,icons,problems,models,identities,decisions}))
for(const f of ['index.html','style.css','app.js','grid.svg']) cpSync('web/'+f,'dist/'+f)
cpSync('node_modules/katex/dist/katex.min.css','dist/katex.min.css')
cpSync('node_modules/katex/dist/fonts','dist/fonts',{recursive:true})
mkdirSync('dist/snippets')
for(const id of Object.keys(files)) cpSync('snippets/'+id+'.hpp','dist/snippets/'+id+'.hpp')
execFileSync('python3',['-m','zipfile','-c','cp-comb-snippets.zip','snippets'],{cwd:'dist'})
for(const pkg of ['katex','highlight.js','lucide-static']){
    const base='node_modules/'+pkg+'/'
    cpSync(base+readdirSync(base).find(n=>/^LICENSE/i.test(n)),'dist/'+pkg+'-LICENSE.txt')
}
console.log(topics.length+' topics, '+Object.keys(files).length+' headers')
