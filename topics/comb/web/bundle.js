// The build emits dependencies in topological order, including transitive ones.
function bundleOrder(files,ids){
    return [...new Set(ids.flatMap(id=>[...files[id].deps,id]))]
}
function bundleSource(files,units,ids){
    const includes=new Set(), bodies=[]
    for(const id of bundleOrder(files,ids)){
        const guard='CP_COMB_'+id.toUpperCase()+'_HPP'
        const body=units[id].replace(/^#include <[^>]+>\n/gm,line=>{includes.add(line);return ''})
        bodies.push('#ifndef '+guard+'\n#define '+guard+'\n'+body+'#endif\n')
    }
    return [...includes].sort().join('')+'\n'+bodies.join('\n')
}
const selection=new Set()
let bundleUnits
function bundlePanel(draw){
    const box=document.querySelector('#bundle')
    let code='', version=0
    box.innerHTML=`<strong>组合模板</strong><p class="note">勾选模板后自动补齐依赖。搜索时保留已选项。</p>
    <div class="tags"></div><p role="status"></p><div class="actions">
    <button class="primary" id="copy-pack">复制合并代码</button>
    <button class="secondary" id="save-pack">下载 .hpp</button>
    <button id="clear-pack">清空</button></div>`
    const status=box.querySelector('[role=status]'), copy=$('#copy-pack'), save=$('#save-pack')
    async function update(){
        const token=++version, ids=[...selection]
        code=''
        copy.disabled=save.disabled=true
        const order=bundleOrder(files,ids)
        box.querySelector('.tags').innerHTML=order.map(id=>selection.has(id)?
            `<button data-drop="${id}" aria-label="移除 ${id}">${id} ×</button>`:`<a href="#api-${id}">${id} · 依赖</a>`).join('')
        status.textContent=ids.length?'正在合并…':'尚未选择模板'
        if(!ids.length)return
        try{
            bundleUnits??=fetch(data.bundle).then(r=>{if(!r.ok)throw Error();return r.json()})
            const units=await bundleUnits
            if(version!==token)return
            code=bundleSource(files,units,ids)
            status.textContent=`已选 ${ids.length} 个，含依赖共 ${order.length} 个 · ${code.trimEnd().split('\n').length} 行`
            copy.disabled=save.disabled=false
        }catch{
            bundleUnits=null
            if(version!==token)return
            status.innerHTML='加载失败，<button>点击重试</button>'
            status.querySelector('button').onclick=update
        }
    }
    $('#module-list').onchange=e=>{
        const id=e.target.dataset.pick
        if(!id)return
        if(e.target.checked)selection.add(id)
        else selection.delete(id)
        update()
    }
    box.querySelector('.tags').onclick=e=>{
        if(selection.delete(e.target.dataset.drop)){draw();update()}
    }
    $('#clear-pack').onclick=()=>{selection.clear();draw();update()}
    copy.onclick=async()=>{
        const token=version
        try{
            await navigator.clipboard.writeText(code)
            if(token===version)status.textContent='已复制合并代码'
        }catch{if(token===version)status.textContent='剪贴板不可用，请下载头文件'}
    }
    save.onclick=()=>{
        const a=document.createElement('a')
        a.href=URL.createObjectURL(new Blob([code],{type:'text/plain'}))
        a.download='cp_comb.hpp'
        a.click()
        setTimeout(()=>URL.revokeObjectURL(a.href),30000)
    }
    update()
}
