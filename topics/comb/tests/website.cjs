// Optional browser checks. Run with Playwright available and a local static server.
const { chromium } = require('playwright')
const assert = require('node:assert/strict')

async function check(browser) {
    const page = await browser.newPage({
        viewport: { width: 375, height: 844 },
        permissions: ['clipboard-read', 'clipboard-write']
    })
    const errors = []
    page.on('pageerror', e => errors.push(e.message))
    page.on('response', r => { if (!r.ok()) errors.push(r.url() + ' ' + r.status()) })
    await page.goto(process.argv[2] || 'http://127.0.0.1:8000/')
    await page.waitForSelector('.rows')
    assert(await page.evaluate(()=>Object.values(data.files).every(f=>!f.code)))
    await page.click('nav a[href="#guide"]')
    await page.click('[data-copy="fps"]')
    await page.waitForFunction(async()=>data.files.fps.code===await navigator.clipboard.readText())
    await page.evaluate(()=>{location.hash='select'})
    await page.waitForSelector('#estimate')
    await page.evaluate(()=>{
        const fields=[...document.querySelectorAll('.constraints input')]
        function test(kind,values,word){
            const select=document.querySelector('#kind')
            select.value=kind
            values.forEach((v,i)=>fields[i].value=v)
            select.dispatchEvent(new Event('input',{bubbles:true}))
            const text=document.querySelector('#estimate').innerText
            if(!text.includes(word))throw Error(text)
        }
        test('bin',['9223372036854775807',1,7],'直接返回 0')
        test('bin',[10,4,12],'BinomialMod')
        test('mul',[100,100,998244353],'单模')
        test('mul',[100,100,1000000007],'三模')
        test('sets',[22],'超出内存')
    })
    await page.click('a[href="#twelve"]')
    await page.waitForSelector('.twelve')
    await page.evaluate(()=>{
        const [a,b]=document.querySelectorAll('.sliders input')
        for(let n=0;n<=5;n++)for(let k=0;k<=3;k++){
            a.value=n
            b.value=k
            a.dispatchEvent(new Event('input',{bubbles:true}))
            const sets=Array.from({length:12},()=>new Set())
            for(let r=0;r<k**n;r++){
                const boxes=Array(k).fill('')
                for(let i=0;i<n;i++)boxes[Math.floor(r/k**i)%k]+=i
                for(let row=0;row<4;row++){
                    const v=boxes.map(x=>row%2?x.length:x)
                    if(row>=2)v.sort()
                    const key=JSON.stringify(v)
                    sets[3*row].add(key)
                    if(boxes.every(x=>x.length<=1))sets[3*row+1].add(key)
                    if(boxes.every(x=>x.length))sets[3*row+2].add(key)
                }
            }
            const actual=[...document.querySelectorAll('[data-cell]')].map(b=>+b.textContent)
            if(actual.join()!==sets.map(s=>s.size).join())throw Error([n,k,actual])
        }
    })
    const routes = await page.evaluate(() => [
        ...data.topics.map(t => t.id), ...Object.keys(data.files).map(f=>'api-'+f), 'select','twelve','pitfalls','bundle', 'guide', 'roadmap', 'model',
        ...data.models.map((_,i) => 'model-' + i), 'decide', ...data.decisions.map((_,i) => 'decide-' + i), 'practice', 'transforms', 'fixed-lab', 'set-lab', 'experiment'
    ])
    for (const id of routes) {
        await page.evaluate(id => {
            history.replaceState(null, '', '#' + id)
            return render()
        }, id)
        if (id.startsWith('model-')) {
            assert.equal(await page.locator('[data-demo]').count(), 1, id)
            assert.equal(await page.locator('.io-pair pre').count(), 2, id)
        }
        assert(await page.evaluate(() =>
            document.body.scrollWidth <= innerWidth && !document.body.innerText.includes('undefined')
        ), id)
    }
    const count = await page.evaluate(() => {
        const a = document.querySelectorAll('.sliders input')
        let n = 0
        for (let i=0; i<=14; i++) for (let j=1; j<=6; j++) for (let k=0; k<=8; k++) {
            a[0].value=i
            a[1].value=j
            a[2].value=k
            a[0].dispatchEvent(new Event('input', {bubbles:true}))
            const results = [...document.querySelectorAll('.lead b')].map(x => Number(x.textContent))
            if (results.length !== 3 || new Set(results).size !== 1 || !Number.isFinite(results[0]))
                throw Error([i,j,k,results])
            n++
        }
        return n
    })
    await page.click('a[href="#fixed-lab"]')
    await page.waitForSelector('.fixed-summary')
    const checks = await page.evaluate(() => {
        const [size,target] = document.querySelectorAll('.sliders input')
        let cases = 0
        for (let n=1; n<=10; n++) {
            size.value=n
            size.dispatchEvent(new Event('input',{bubbles:true}))
            // Independent subset DP counts permutations by number of fixed points.
            const dp=Array.from({length:1<<n},()=>Array(n+1).fill(0))
            dp[0][0]=1
            for(let mask=0;mask<(1<<n);mask++){
                const pos=mask.toString(2).split('1').length-1
                for(let i=0;i<n;i++)if(!(mask>>i&1))
                    for(let t=0;t<=pos;t++)dp[mask|(1<<i)][t+(pos===i?1:0)]+=dp[mask][t]
            }
            const row=dp[(1<<n)-1]
            let marked=1
            for(let k=0;k<=n;k++){
                if(k===0)for(let i=2;i<=n;i++)marked*=i
                if(k>0)marked/=k
                target.value=k
                target.dispatchEvent(new Event('input',{bubbles:true}))
                const values=[...document.querySelectorAll('.fixed-summary b')].map(x=>Number(x.textContent))
                const expected=[row[k],row.slice(k).reduce((x,y)=>x+y),marked]
                if(values.join()!==expected.join())throw Error([n,k,values,expected])
                cases++
            }
        }
        return cases
    })
    assert.equal(checks,65)
    await page.click('nav a[href="#guide"]')
    const search = page.locator('[aria-label="搜索模板接口"]')
    await search.fill('Holonomic')
    await page.check('[data-pick="holonomic"]')
    await search.fill('MultiFPS')
    await page.check('[data-pick="multivariate"]')
    await page.click('#copy-pack')
    await page.waitForFunction(()=>document.querySelector('#bundle [role=status]').textContent.includes('已复制'))
    const pack=await page.evaluate(()=>navigator.clipboard.readText())
    assert.equal(pack.match(/#define CP_COMB_FPS_HPP/g).length,1)
    assert(pack.includes('struct Holonomic') && pack.includes('class MultiFPS'))
    assert(!pack.includes('#include "'))
    const ready=page.waitForEvent('download')
    await page.click('#save-pack')
    const download=await ready
    assert.equal(require('node:fs').readFileSync(await download.path(),'utf8'),pack)
    await page.click('[data-drop="holonomic"]')
    assert(await page.isChecked('[data-pick="multivariate"]'))
    await page.click('#clear-pack')
    assert(await page.isDisabled('#copy-pack'))
    await search.fill('SetFPS::partitions')
    assert.equal(await page.locator('.module').count(),1)
    await page.click('.module summary')
    assert(await page.locator('.module a[href="#set-partitions"]').isVisible())
    await search.fill('YoungDiagram::hook')
    assert(await page.locator('.module [data-copy="young"]').isVisible())
    await search.fill('cp::ProductTree::interpolate')
    assert(await page.locator('.module [data-copy="fps"]').isVisible())
    await page.click('nav a[href="#practice"]')
    await page.selectOption('#platform','verified')
    assert.equal(await page.locator('.task').count(),await page.evaluate(()=>data.problems.filter(p=>p.cases).length))
    await page.selectOption('#platform','cf')
    assert(await page.locator('.task').count() > 0)
    await page.click('nav a[href="#model"]')
    await page.click('.tabs a[href="#decide"]')
    await page.fill('[aria-label="搜索决策索引"]','禁位排列')
    await page.locator('.direction a[href="#rook"]').first().click()
    await page.waitForSelector('[data-copy="rook"]')
    await page.click('nav a[href="#model"]')
    await page.fill('[aria-label="搜索建模案例"]','技能')
    await page.selectOption('[aria-label="按思考方法筛选"]','集合与覆盖')
    await page.locator('.case').first().click()
    await page.click('.explain summary')
    assert(await page.locator('.explain p').isVisible())
    const href = await page.locator('.actions a[download]').getAttribute('href')
    const response = await page.request.get(new URL(href, page.url()).href)
    assert(response.ok())
    await page.click('[data-demo]')
    await page.waitForFunction(async source => await navigator.clipboard.readText() === source, await response.text())
    await page.click('.tabs a[href="#set-lab"]')
    await page.waitForSelector('.lab-grid')
    const setChecks = await page.evaluate(() => {
        const people = [...document.querySelectorAll('.lab-people button')]
        const op = document.querySelector('#operation')
        const target = document.querySelector('#mask')
        let checks = 0
        for (const mode of ['OR','AND']) {
            op.value=mode
            for(let m=0; m<256; m++){
                people.forEach((b,i)=>b.setAttribute('aria-pressed', String(Boolean(m>>i&1))))
                target.value=String(m%8)
                op.dispatchEvent(new Event('change',{bubbles:true}))
                const rows=[...document.querySelectorAll('.lab-grid tbody tr')]
                const read=row=>[...row.querySelectorAll('td')].map(x=>+x.textContent)
                const exact=read(rows[7]), brute=read(rows[8])
                const count=people.filter(b=>b.getAttribute('aria-pressed')==='true').length
                if (exact.length!==8 || exact.join()!==brute.join() ||
                    exact.reduce((x,y)=>x+y,0)!==2**count-1) throw Error([mode,m,exact,brute])
                checks+=8
            }
        }
        return checks
    })
    await page.click('a[href="#transforms"]')
    await page.fill('[aria-label="筛选公式"]','交错')
    assert(await page.locator('.identity').count() > 0)
    await page.click('nav a[href="#library"]')
    await page.setViewportSize({width:1280,height:860})
    await page.fill('input','广义二项式')
    await page.locator('.row a').first().click()
    await page.click('[data-copy]')
    await page.waitForSelector('#toast.show')
    assert.equal(await page.evaluate(() => navigator.clipboard.readText()),
        await page.evaluate(() => data.files.modint.code))
    await page.click('[data-run]')
    await page.waitForFunction(()=>document.querySelector('#toast').textContent.includes('main'))
    const demo=await page.evaluate(()=>navigator.clipboard.readText())
    assert(demo.includes('namespace cp {') && demo.includes('using namespace cp;'))
    assert(demo.includes('int main()') && !demo.includes('#include "modint.hpp"'))
    await page.click('[data-minimal]')
    await page.waitForFunction(async()=> (await navigator.clipboard.readText()).startsWith('using namespace cp;'))
    // CP Graph scale tiers and sticky reading panes on wide displays.
    for(const [width,height,scale] of [[1440,900,1],[2560,1080,1.15],[3440,1440,1.4],
            [3840,1600,1.75],[5120,1440,2],[5120,2160,2]]){
        await page.setViewportSize({width,height})
        for(const id of ['library','inv','api-fps','model-44','bundle']){
            await page.evaluate(id=>{history.replaceState(null,'','#'+id);return render()},id)
            await page.evaluate(()=>document.fonts.ready)
            const state=await page.evaluate(id=>{
                const rect=selector=>document.querySelector(selector).getBoundingClientRect()
                if(document.documentElement.scrollWidth>innerWidth+1)return 'horizontal overflow'
                if(id==='library')return Math.round(rect('main').width)
                if(id==='bundle'){
                    if(rect('.module-tools').right>rect('#module-list').left)return 'bundle overlap'
                    return true
                }
                const left=rect('.reader-toc'), center=rect('article'), right=rect('.source-panel')
                if(!left.width||left.right>center.left||center.right>right.left)return 'column overlap'
                if(innerWidth===5120 && Math.round(rect('main').width)!==4500)return 'reader width'
                const panel=document.querySelector('.source-panel pre')
                window.scrollTo(0,600)
                if(rect('.source-panel').top>50||rect('.source-panel').bottom>innerHeight+1)return 'sticky pane'
                if(id==='inv'){
                    const y=scrollY
                    panel.scrollTop=100
                    if(!panel.scrollTop||scrollY!==y)return 'code scroll'
                }
                return true
            },id)
            assert.equal(state,id==='library'?Math.round(Math.min(width*.93,(scale===2?2050:scale===1?1536:1760)*scale)):true,width+' '+id)
        }
    }
    await page.evaluate(()=>{location.hash='inv'})
    await page.waitForSelector('.source-panel [data-copy]')
    await page.setViewportSize({width:390,height:844})
    await page.waitForSelector('article .source-panel')
    await page.waitForSelector('article [data-copy]')
    await page.setViewportSize({width:5120,height:1440})
    await page.waitForSelector('main > .source-panel [data-copy]')
    assert.equal(await page.locator('[data-copy]').count(),1)
    assert.deepEqual(errors, [])
    console.log(setChecks, 'set inversion targets passed')
    console.log(routes.length, 'routes and', count, 'allocation cases and', checks, 'inversion cases passed')
}

chromium.launch().then(async browser => {
    try { await check(browser) }
    finally { await browser.close() }
}).catch(error => { console.error(error); process.exitCode = 1 })
