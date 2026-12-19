#include <assert.h>
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

struct edge {int to, dis;};

struct graph
{
    int n;
    vector<vector<edge>> e;
    graph(int _n) : n(_n), e(_n + 1) {}
    void add(int u, int v, int w) {e[u].push_back({v, w});}
};

struct reg
{
    int l, r;
    reg(int _l, int _r) : l(_l), r(_r) {if(l > r) swap(l, r);}
    bool in(const reg &re) const {return re.l <= l && r <= re.r;}
    bool out(const reg &re) const {return re.r < l || r < re.l;}
    reg lm(void) const {return reg(l, (l + r) / 2);}
    reg mr(void) const {return reg((l + r) / 2, r);}
    int len(void) const {return r - l + 1;}
};

struct hld
{
    int tm;
    const graph &g;
    vector<int> dfn, top, dep, fa, sz, mx, w;
    void dfs1(int u, int p)
    {
        dep[u] = dep[p] + 1, fa[u] = p, sz[u] = 1, mx[u] = 0;
        for(const auto &i : g.e[u]) if(i.to != p)
        {
            dfs1(i.to, u), sz[u] += sz[i.to];
            if(sz[i.to] > sz[mx[u]]) mx[u] = i.to;
        }
    }
    void dfs2(int u, int _top)
    {
        dfn[u] = ++tm, top[u] = _top;
        if(mx[u]) dfs2(mx[u], _top);
        for(const auto &i : g.e[u])
            if(i.to != mx[u] && i.to != fa[u]) dfs2(i.to, i.to);
            else if(i.to == fa[u]) w[dfn[u]] = i.dis;
    }
    hld(const graph &_g, int rt) :
        tm(0), g(_g),
        dfn(_g.n + 1),
        top(_g.n + 1),
        dep(_g.n + 1),
        fa(_g.n + 1),
        sz(_g.n + 1),
        mx(_g.n + 1),
        w(_g.n + 1)
    {
        dfs1(rt, 0), dfs2(rt, rt);
    }
    vector<reg> path(int x, int y)
    {
        vector<reg> res;
        for(;top[x] != top[y]; x = fa[top[x]])
        {
            if(dep[top[x]] < dep[top[y]]) swap(x, y);
            res.push_back(reg(dfn[x], dfn[top[x]]));
        }
        if(dep[x] < dep[y]) swap(x, y);
        if(dfn[y] + 1 <= dfn[x])
            res.push_back(reg(dfn[y] + 1, dfn[x])); // +1 : 不要LCA
        return res;
    }
};


struct stb
{
    int l, r, size, lgsz;
    vector<vector<int>> tb;
    stb(int *p, reg re) : l(re.l), r(re.r), size(re.len())
    {
        lgsz = (int)log2(size) + 1;
        tb.resize(size, vector<int>(lgsz));
        for(int i = l; i <= r; ++i) tb[i - l][0] = p[i];
        for(int k = 1; k < lgsz; ++k)
            for(int i = 0; i + (1<<(k-1)) < size; ++i)
                tb[i][k] = max(tb[i][k-1], tb[i+(1<<(k-1))][k-1]);
    }
    int que(reg re)
    {
        int k = log2(re.len());
        int ql = re.l, qr = re.r - (1 << k) + 1;
        return max(tb[ql - l][k], tb[qr - l][k]);
    }
};

struct mfset
{
    int cnt, size;
    vector<int> fa;
    mfset(int n) : cnt(n), size(n), fa(n + 1)
    {
        for(int i = 1; i < n; ++i) fa[i] = i;
    }
    int find(int x) {return x == fa[x] ? x : fa[x] = find(fa[x]);}
    void merge(int x, int y)
    {
        int fx = find(x), fy = find(y);
        if(fx != fy) --cnt, fa[fx] = fy;
    }
};

int main(void)
{
    int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    graph g(n);
    mfset st(n);
    for(int i = n / 2; i >= 1; --i)
        if(m - i + 1 > 0)
            for(int j = i; j + i <= n; j += i)
                if(st.find(j) != st.find(j + i))
                    g.add(j, j + i, m + 1 - i),
                    g.add(j + i, j, m + 1 - i),
                    st.merge(j, j + i);
    hld tp(g, 1);
    stb tb(tp.w.data(), reg(1, n));
    while(q--)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        int ans = 0;
        vector<reg> que = tp.path(a, b);
        for(const auto &i : que) ans = max(ans, tb.que(i));
        printf("%d\n", ans);
    }
    return 0;
}
