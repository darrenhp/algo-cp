"""Generate one searchable lesson index and mount the shared site navigation."""
import json
from supplements import ds_catalog, game_chapters, supplements
from subjects import regroup
import re
from urllib.parse import unquote, quote
from html import unescape
from library import build_library

def build_navigation(out, topics, dp_rows, catalog, notes, manifest):
    lessons = [(row[1],row[6],row[7]) for row in dp_rows]
    items = {}
    def add(key, title, url, keywords=''):
        items[key] = dict(title=title, url=url, keywords=keywords, related=[])

    for row in ds_catalog(topics):
        key = row['id']
        add('ds/'+key, row['title'], 'ds/#'+key, row['name']+' '+key)
    for i, line in enumerate((topics/'graph/web/catalog.txt').read_text().splitlines(),1):
        key,title,alias = line.split('|')[:3]
        add('graph/'+key, title, f'graph/#map/{i}', alias+' '+key)
    for row in json.loads((topics/'comb/dist/data.js').read_text().removeprefix('const data='))['topics']:
        add('comb/'+row['id'], row['title'], 'comb/#'+row['id'], row['file']+' '+row['id'])
    for line in (topics/'greedy/web/lessons.txt').read_text().splitlines():
        key,_,group,title,file = line.split('|')[:5]
        add('greedy/'+key,title,'greedy/#read/'+key,group+' '+file)
    strings = (topics/'string/topics.js').read_text().split('`')[1].strip().splitlines()
    for i,line in enumerate(strings):
        _,title,alias,_,file,problems = line.split('|')[:6]
        add(f'string/{i}', title, f'string/#map/{i}', alias+' '+file+' '+problems)
    for chapter in game_chapters(topics):
        key = chapter['id']
        add('game/'+key, chapter['title'], 'game/#'+key, ' '.join([key, *chapter['keywords']]))
    geometry_names=dict(line.split('|') for line in (topics/'geometry/titles.txt').read_text().splitlines())
    for group,file,desc,_,_ in catalog:
        if group=='geometry' and file[:-4] in geometry_names:
            add('geometry/'+file[:-4],geometry_names[file[:-4]],'geometry/#'+file,desc)
    examples=json.loads((topics/'geometry/catalog.json').read_text())['examples']
    for file,title in examples.items():
        key='geometry/example-'+file[:-4]
        add(key,title,'geometry/#'+file,file)
        items[key]['exampleFile']='geometry/examples/'+file
        assert (out/'library'/items[key]['exampleFile']).is_file()
    for i,(title,source,task) in enumerate(lessons):
        add('dp/'+title,title,f'dp/#library/{i}',(source or '')+' '+(task or ''))
    pages = [out/'index.html',out/'lab/article/index.html']
    for href,title in re.findall(r'<a href="([^"]+\.html)"[^>]*>(.*?)</a>',pages[1].read_text(),re.S):
        url='lab/article/'+unquote(href)
        if '..' in url or not (out/url).is_file():
            continue
        pages.append(out/url)
        add('article/'+url.split('/')[-1],unescape(re.sub('<[^>]+>','',title)).strip(),url)
    for name,title in zip(['rooted-tree','array','geometry2d','geometry3d','number-theory','string','game','calculator'],
                          ['图与树','一维数组','二维几何','三维几何','数论','字符串','博弈','计算器']):
        add('lab/'+name,title+'实验室','lab/#'+name)

    def connect(a,b):
        for src,dest in [(a,b),(b,a)]:
            if dest not in items[src]['related']:
                items[src]['related'].append(dest)

    for file in examples:
        origin=topics/'geometry'/('verify/codeforces' if file[0].isdigit() else 'examples')/file
        for module in re.findall(r'include/geometry/(\w+)[.]hpp',origin.read_text()):
            connect('geometry/example-'+file[:-4],'geometry/'+module)
    connect('game/overview','game/problem-index')
    connect('game/overview','lab/game')
    connect('game/problem-index','lab/game')
    for slug,title in [('sequence-index','经典数列与生成函数速查'),('binomial-index','组合恒等式速查')]:
        add('comb/'+slug, title, 'comb/#'+slug, '打表 识别 公式速查 '+slug)
    extra = dict(supplements(topics))
    for key, row in extra.items():
        assert key not in items, key
        group, slug = key.split('/')
        add(key,row['title'],group+'/#'+slug,slug+' '+row['example']+' '+row.get('alias',''))
        items[key]['supplement'] = True
    for key, row in extra.items():
        for other in row['related']:
            connect(key,other)
    for key, alias in [('ds/mo_updates','mos_with_update'), ('graph/tree_mo','mos_on_tree'),
                       ('graph/tree_mo_updates','mos_on_tree_with_update')]:
        items[key]['keywords'] += ' '+alias+'.hpp'
    connect('ds/mo_updates','graph/tree_mo_updates')
    connect('graph/tree_mo','graph/tree_mo_updates')
    connect('ds/mo','graph/tree_mo')
    connect('ds/affine_sum','ds/actions')
    for peer in ('ds/lazy_segtree','ds/affine_sum','ds/range_fenwick','ds/range_stats','ds/beats'):
        connect('ds/range_segtree',peer)
    connect('ds/lazy_segtree','ds/actions')
    for peer in ('ds/fenwick','ds/actions','ds/affine_sum','ds/lazy_segtree','graph/hld'):
        connect('ds/range_fenwick',peer)
    connect('ds/sparse_table','ds/segtree')
    connect('ds/sparse_table','ds/lazy_segtree')
    connect('ds/segtree','ds/lazy_segtree')
    connect('ds/segtree','ds/monoid')
    for peer in ('ds/monoid','ds/segtree','ds/treap','string/8','string/26'):
        connect('ds/string_hash_monoid',peer)
    connect('ds/max_subarray','ds/monoid')
    items['ds/affine_sum']['keywords'] += ' 加乘求和.hpp'
    items['ds/max_subarray']['keywords'] += ' 最大字段和.hpp'
    connect('graph/hld','lab/rooted-tree')
    connect('graph/hld','graph/lazy_hld')
    connect('graph/strongly_connected_components','graph/two_sat')
    connect('graph/strongly_connected_components','ds/partial_unionfind')
    connect('ds/partial_unionfind','graph/kruskal_tree')
    connect('ds/weighted_dsu','graph/difference_constraints')
    connect('ds/unionfind','graph/boruvka')
    connect('ds/wavelet_matrix','string/67')
    connect('ds/kd_tree','geometry/kd_tree')
    connect('ds/rectangle_union','geometry/rectangle_union')
    connect('graph/matrix_tree','comb/kirchhoff')
    # 用上游优化版名称也能找到通用实现，具体性能差异见复用表。
    items['comb/runtime-mod']['keywords'] += ' barrett barrett_reduction'
    items['comb/modint']['keywords'] += ' montgomery_modint montogomery'
    items['comb/ntt']['keywords'] += ' simd_ntt'
    items['graph/strongly_connected_components']['keywords'] += ' incremental_scc 增量强连通分量'
    items['ds/partial_unionfind']['keywords'] += ' persistent_dsu 历史连通性'
    items['ds/weighted_dsu']['keywords'] += ' potentialized_unionfind 势能并查集'
    connect('ds/monotone_queue','lab/array')

    routes = [
        ['树上路径','怎样快速求一条树上路径的区间和？',
         ['ds/segtree','graph/hld','graph/lazy_hld'],['维护区间和','把路径拆成区间','支持整段修改']],
        ['字符串匹配','怎样统计不含禁用子串的方案数？',
         ['string/6','string/24','dp/自动机上 DP'],['匹配一个模式','合并多个模式','按状态计数']],
        ['斜率优化','转移代价是一次函数时，怎样加速？',
         ['geometry/convex_hull','dp/斜率优化 · CHT','ds/li_chao'],['理解凸包','把决策变成直线','维护乱序直线']],
        ['凸函数 DP','怎样把序列调整成严格递增？',
         ['dp/Slope Trick','ds/slope_trick','article/slopeTrick讲解_中文.html'],['分析 CF 713C','用双堆维护折点','阅读专题推导']]
    ]
    for _,_,keys,_ in routes:
        for a,b in zip(keys,keys[1:]):
            connect(a,b)
    for i,(title,source,_) in enumerate(lessons):
        if source and '/' in source:
            group,file = source.split('/')[0],source.split('/')[-1]
            key=group+'/'+file
            if group=='string':
                key=next((k for k,v in items.items() if k.startswith('string/') and file in v['keywords'].split()),key)
            if key in items:
                connect('dp/'+title,key)
    for a,b in [('game/sg-algebra','dp/博弈 DP 与 SG 函数'),
                ('game/bipartite-path','graph/bipartite_matching'),
                ('greedy/fractional','dp/0/1 背包与完全背包'),('greedy/matroidBasis','graph/matroid_intersection')]:
        connect(a,b)
    for key in items:
        if key.startswith('geometry/'):
            connect(key,'lab/geometry3d' if key.split('/')[1] in ['space','point3d','polyhedron'] else 'lab/geometry2d')
        if key.startswith('string/'):
            connect(key,'lab/string')
    sections = build_library(out, topics, items, manifest['entries'], notes, dp_rows)
    # 讲解可以跨专题，使用不同源码的同名算法必须显式关联，避免无意维护两份实现。
    by_title = {}
    for key, item in items.items():
        if 'source' not in item:
            continue
        peers = by_title.setdefault(item['title'], [])
        for peer in peers:
            if items[peer]['source'] != item['source'] and peer not in item['related']:
                raise ValueError(f"请复用同一模板或关联不同变体: {key}, {peer}")
        peers.append(key)

    # 代码页签只能引用该入口本身或实际依赖，防止模板调整后展示无关源码。
    views = {
        'graph/hld': [
            ('重链剖分','graph/detail/heavy_light.hpp'),
            ('链编号','graph/detail/chain_layout.hpp'),
            ('路径与子树','graph/detail/tree_ranges.hpp'),
            ('路径与子树求和','graph/tree/hld.hpp'),
            ('区间加与求和','ds/range_fenwick.hpp'),
        ],
        'graph/strongly_connected_components': [
            ('静态与增量 SCC','graph/structure/strongly_connected_components.hpp'),
            ('分量编号','graph/detail/scc_index.hpp'),
            ('缩点图','graph/detail/condensation.hpp'),
        ],
    }
    for key, tabs in views.items():
        entry = manifest['entries'][items[key]['source']]
        reachable, pending = set(), [entry]
        while pending:
            file = pending.pop()
            if file not in reachable:
                reachable.add(file)
                pending.extend(manifest['headers'][file]['direct'])
        files = {file for label, file in tabs}
        assert entry in files and files <= reachable, (key, files - reachable)
        items[key]['files'] = tabs
    aliases = regroup(items, sections)
    aliases['#/ds/range_bit'] = '#/ds/range_fenwick'
    aliases['#/code/ds/range_bit'] = '#/code/ds/range_fenwick'
    for key,item in items.items():
        group,slug = key.split('/',1)
        if group == 'article':
            item['article'] = item['url']
        old = '#/'+group+'/'+quote(slug, safe='')
        item['url'] = '#/'+item.get('subject',group)+'/'+quote(slug, safe='')
        if old != item['url']:
            aliases[old] = item['url']
    assert len({item['url'] for item in items.values()})==len(items), 'Duplicate application route'
    for key,item in items.items():
        assert all(peer in items for peer in item['related']), key
        if 'source' in item:
            assert (out/'library'/manifest['entries'][item['source']]).is_file(), key
    bundle=json.dumps(dict(items=items,routes=routes,sections=sections,aliases=aliases,**manifest),ensure_ascii=False,separators=(',',':'))
    (out/'site-index.js').write_text('window.algoCP='+bundle+';')
    for path in pages[1:]:
        with path.open('a') as article:
            article.write('<style>@media(max-width:860px){.layout>.content,.layout>.sidebar{min-width:0;overflow-x:auto}.layout{grid-template-columns:minmax(0,1fr)}a,code{overflow-wrap:anywhere}.header-right{flex-wrap:wrap}}</style>')
    print(len(items),'navigation entries,',len(pages),'pages')
