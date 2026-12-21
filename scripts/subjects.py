"""Keep persistent lesson identifiers stable when moving between subjects."""
from urllib.parse import quote

# List in reading order. Templates may be shared by several independent lessons.
MOVED = {
    'poly': {
        '快速卷积': 'fft ntt mul-pre crt ntt-double cdq online semi-online middle-product translation',
        '形式幂级数': 'fps-order inv inv-high logexp pow newton-high implicit ode sparse-fps sparse-div',
        '多项式运算': 'divmod shift poly-gcd poly-xgcd half-gcd mod-power rational-reduce product-fps',
        '求值与插值': 'interpolation multipoint product-tree chirp weighted_polynomial factorial_power',
        '线性递推': 'bm kitamasa bostan spectral-bostan rec-many rec-sum rec-stride repeated pade holonomic matrix-block holonomic-fast',
        '生成函数建模': 'egf-mark species connected lagrange bernoulli subset-sum bounded-compare ode-model automaton riordan rooted-ogf dissymmetry block-egf',
        '多元与复合': 'compose revert projection bivariate diagonal macmahon good box-product box-inv multi-bostan multi_ntt',
    },
    'probability': {
        '期望与分布': 'linearity pgf collect',
        '随机游走与吸收时间': 'walk exit-moments',
    },
    'linear': {
        '矩阵与线性映射': 'matrix',
        '行列式与特征多项式': 'pencil',
    }
}

def regroup(items, sections):
    for group, categories in MOVED.items():
        dest = sections.setdefault(group, {})
        for name, slugs in categories.items():
            for slug in slugs.split():
                key = 'comb/'+slug
                item = items[key]
                sections['comb'][item['category']].remove(key)
                item.update(subject=group, category=name)
                item['keywords'] += ' '+name
                dest.setdefault(name, []).append(key)
    sections['comb'] = {name:keys for name,keys in sections['comb'].items() if keys}
    for group, categories in sections.items():
        for name, keys in categories.items():
            for key in keys:
                assert items[key].get('subject',key.split('/')[0]) == group and items[key]['category']==name
    # Cross-list offline techniques without changing their canonical reader or progress.
    sections['misc']['离线算法与莫队'] = [
        'ds/cdq','ds/parallel_bs','ds/mo','ds/mo_updates','ds/rollback_mo',
        'graph/tree_mo','graph/tree_mo_updates']
    for group, categories in sections.items():
        for keys in categories.values():
            for key in keys:
                assert key in items, key
    return {
        '#/comb/category/'+quote(name,safe=''):'#/poly'
        for name in ('多项式与生成函数','高阶卷积与复合','递推与插值')
    }
