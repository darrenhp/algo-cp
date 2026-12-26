"""Keep persistent lesson identifiers stable when moving between subjects."""
from urllib.parse import quote

# List in reading order. Templates may be shared by several independent lessons.
MOVED = {
    'comb': {
        '经典数列与恒等式': 'sequence-index binomial-index fibonacci lucas_numbers catalan stirling1 stirling2 bell eulerian derange partitions harmonic_numbers zeta_even',
        '格路径': 'narayana paths cycle lah motzkin runs raney dyck-tree corridor',
    },
    'ds': {
        '莫队': 'ds/mo ds/mo_updates misc/hilbert ds/rollback_mo graph/tree_mo graph/tree_mo_updates',
    },
    'poly': {
        '快速卷积': 'karatsuba convolution_u64 index_product cyclic_tensor block_convolution convolution_mod64 fft ntt mul-pre crt ntt-double cdq online semi-online middle-product translation',
        '形式幂级数': 'fps-order inv inv-high logexp pow newton-high implicit ode sparse-fps sparse-div online_fps',
        '多项式运算': 'divmod shift poly-gcd poly-xgcd half-gcd mod-power rational-reduce product-fps partial_fractions composed_roots series_products',
        '求值与插值': 'interpolation multipoint root_candidates product-tree chirp newton_basis vandermonde_transpose weighted_polynomial factorial_power',
        '线性递推': 'bm kitamasa composite_recurrence bostan spectral-bostan rec-many rec-sum rec-stride repeated pade holonomic matrix-block holonomic-fast',
        '生成函数建模': 'egf-mark species connected lagrange bernoulli subset-sum bounded-compare ode-model automaton riordan rooted-ogf dissymmetry block-egf',
        '多元与复合': 'compose revert projection bivariate diagonal macmahon good box-product box-inv multi-bostan multi_ntt multivariate_fps revert_2d',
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
                key = slug if '/' in slug else 'comb/'+slug
                item = items[key]
                sections[key.split('/')[0]][item['category']].remove(key)
                item.update(subject=group, category=name)
                item['keywords'] += ' '+name
                dest.setdefault(name, []).append(key)
    for group, categories in sections.items():
        sections[group] = {name:keys for name,keys in categories.items() if keys}
    # 莫队和分块相邻，原始讲解编号继续用于收藏和进度。
    ds = sections['ds']
    names = [name for name in ds if name != '莫队']
    names.insert(names.index('离线与分块') + 1, '莫队')
    sections['ds'] = {name:ds[name] for name in names}
    for group, categories in sections.items():
        for name, keys in categories.items():
            for key in keys:
                assert items[key].get('subject',key.split('/')[0]) == group and items[key]['category']==name
    aliases = {'#/misc/category/'+quote(name,safe=''):'#/ds/category/'+quote('莫队',safe='')
               for name in ('离线算法', '离线算法与莫队')}
    aliases['#/comb/category/'+quote('格路径与经典数列',safe='')]='#/comb/category/'+quote('经典数列与恒等式',safe='')
    # 章节的地址没有改变，旧分类书签直接落到新的学习分组。
    for old, new in [
        ('导论与题单', '导读与题单'),
        ('I. 公平组合游戏 · Nimber 域与 SG 代数', '取石、SG 函数与尼姆数'),
        ('II. 猫鼠追逐与有环图逆推专题', '图上博弈与追逃'),
        ('III. 不平等博弈与超现实数', '不平等博弈与超现实数'),
        ('IV. 零和 · 一般和 · 合作理论与随机博弈', '矩阵、随机与合作博弈'),
        ('V. 竞赛实战模型 · 原著补遗终章', '竞赛建模与搜索'),
    ]:
        assert new in sections['game']
        aliases['#/game/category/'+quote(old, safe='')] = '#/game/category/'+quote(new, safe='')
    return aliases | {
        '#/comb/category/'+quote(name,safe=''):'#/poly'
        for name in ('多项式与生成函数','高阶卷积与复合','递推与插值')
    }
