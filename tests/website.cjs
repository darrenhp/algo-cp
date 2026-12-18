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
    const routes = await page.evaluate(() => [
        ...data.topics.map(t => t.id), 'guide', 'roadmap', 'model',
        ...data.models.map((_,i) => 'model-' + i), 'practice', 'transforms', 'fixed-lab', 'experiment'
    ])
    for (const id of routes) {
        await page.evaluate(id => {
            history.replaceState(null, '', '#' + id)
            render()
        }, id)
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
    await page.click('nav a[href="#practice"]')
    await page.selectOption('#platform','verified')
    assert.equal(await page.locator('.task').count(),await page.evaluate(()=>data.problems.filter(p=>p.cases).length))
    await page.selectOption('#platform','cf')
    assert(await page.locator('.task').count() > 0)
    await page.click('nav a[href="#model"]')
    await page.click('a[href="#transforms"]')
    await page.fill('input','交错')
    assert(await page.locator('.identity').count() > 0)
    await page.click('nav a[href="#library"]')
    await page.setViewportSize({width:1280,height:860})
    await page.fill('input','广义二项式')
    await page.locator('.row a').first().click()
    await page.click('[data-copy]')
    await page.waitForSelector('#toast.show')
    assert.equal(await page.evaluate(() => navigator.clipboard.readText()),
        await page.evaluate(() => data.files.modint.code))
    assert.deepEqual(errors, [])
    console.log(routes.length, 'routes and', count, 'allocation cases and', checks, 'inversion cases passed')
}

chromium.launch().then(async browser => {
    try { await check(browser) }
    finally { await browser.close() }
}).catch(error => { console.error(error); process.exitCode = 1 })
