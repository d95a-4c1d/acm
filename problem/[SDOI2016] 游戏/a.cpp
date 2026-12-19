#include <assert.h>
#include <cstdio>
#include <tuple>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;

const int INF = 123456789123456789;
const int DEL = 0x3f3f3f3f3f3f3f3f;

struct edge{int to, dis;};

struct graph
{
    int n;
    vector<vector<edge>> e;
    graph(int _n) : n(_n), e(_n + 1) {}
    void add(int u, int v, int w) {e[u].push_back({v, w});}
};

// 树剖
struct hld
{
    const graph &g;
    int tm;
    vector<int> dfn, top, dep, dis, fa, sz, mx;
    vector<int> X;
    void dfs1(int u, int p)
    {
        dep[u] = dep[p] + 1, fa[u] = p, sz[u] = 1, mx[u] = 0;
        for(const auto &i : g.e[u]) if(i.to != p)
        {
            dis[i.to] = dis[u] + i.dis;
            dfs1(i.to, u), sz[u] += sz[i.to];
            if(sz[i.to] > sz[mx[u]]) mx[u] = i.to;
        }
    }
    void dfs2(int u, int _top)
    {
        top[u] = _top, dfn[u] = ++tm, X[tm] = dis[u];
        if(mx[u]) dfs2(mx[u], _top);
        for(const auto &i : g.e[u])
            if(i.to != fa[u] && i.to != mx[u]) dfs2(i.to, i.to);
    }
    hld(const graph &_g, int rt) :
        g(_g), tm(0),
        dfn(_g.n + 1),
        top(_g.n + 1),
        dep(_g.n + 1),
        dis(_g.n + 1),
        fa(_g.n + 1),
        sz(_g.n + 1),
        mx(_g.n + 1),
        X(_g.n + 1)
    {
        dfs1(rt, 0), dfs2(rt, rt);
    }
    int lca(int x, int y)
    {
        for(; top[x] != top[y]; x = fa[top[x]])
            if(dep[top[x]] < dep[top[y]]) swap(x, y);
        return dep[x] < dep[y] ? x : y;
    }
    vector<tuple<int, int>> path(int x, int y)
    {
        vector<tuple<int, int>> res;
        for(; top[x] != top[y]; x = fa[top[x]])
        {
            if(dep[top[x]] < dep[top[y]]) swap(x, y);
            res.push_back(make_tuple(dfn[top[x]], dfn[x]));
        }
        if(dep[x] < dep[y]) swap(x, y);
        res.push_back(make_tuple(dfn[y], dfn[x]));
        return res;
    }
};

// 李超

struct line
{
    int k, b;
    line(void) : k(DEL), b(DEL) {}
    line(int _k, int _b) : k(_k), b(_b) {}
    bool exist(void) {return k != DEL;}
    int operator()(int x) {return exist() ? k * x + b : INF;}
};

struct nd
{
    nd *ls, *rs;
    line f;
    int l, r, m, minn;
    const vector<int> &X;
    nd(int _l, int _r, const vector<int> &_X) :
        ls(nullptr), rs(nullptr), f(),
        l(_l), r(_r), m((_l + _r) / 2), minn(INF), X(_X)
    {
        if(l != r) ls = new nd(l, m, X), rs = new nd(m + 1, r, X);
    }
    ~nd(void) {delete ls, delete rs;}
    void pull(void)
    {
        minn = min(f(X[l]), f(X[r]));
        if(ls) minn = min(minn, ls->minn);
        if(rs) minn = min(minn, rs->minn);
    }
    void q(int ql, int qr, line g)
    {
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr)
        {
            if(!f.exist()) return f = g, pull();
            if(f(X[m]) < g(X[m])) swap(f, g);
            if(l != r)
            {
                if(f(X[l]) < g(X[l])) ls->q(ql, qr, f);
                if(f(X[r]) < g(X[r])) rs->q(ql, qr, f);
            }
            f = g, pull();
        }
        else ls->q(ql, qr, g), rs->q(ql, qr, g), pull();
    }
    int q(int ql, int qr)
    {
        if(qr < l || r < ql) return INF;
        if(ql <= l && r <= qr) return minn;
        int ans = min(f(max(X[l], X[ql])), f(min(X[r], X[qr])));
        return min({ans, ls->q(ql, qr), rs->q(ql, qr)});
    }
};

signed main(void)
{
    int n, m;
    scanf("%lld%lld", &n ,&m);
    graph g(n);
    for(int i = 2; i <= n; ++i)
    {
        int u, v, w;
        scanf("%lld%lld%lld", &u, &v, &w);
        g.add(u, v, w), g.add(v, u, w);
    }
    hld tp(g, 1);
    nd sgt(1, n, tp.X);
    while(m--)
    {
        int op, s, t, k, b;
        scanf("%lld", &op);
        if(op == 1)
        {
            scanf("%lld%lld%lld%lld", &s, &t, &k, &b);
            int lca = tp.lca(s, t);
            int s_x = tp.dis[s];
            int m_x = tp.dis[lca];
            line l1(-k, b + k * s_x);
            auto que = tp.path(s, lca);
            for(const auto &i : que)
            {
                int l, r;
                tie(l, r) = i;
                sgt.q(l, r, l1);
            }
            line l2(k, l1(m_x) - k * m_x);
            que = tp.path(lca, t);
            for(const auto &i : que)
            {
                int l, r;
                tie(l, r) = i;
                sgt.q(l, r, l2);
            }
        }
        else
        {
            scanf("%lld%lld", &s, &t);
            int ans = INF;
            auto que = tp.path(s, t);
            for(const auto &i : que)
            {
                int l, r;
                tie(l, r) = i;
                ans = min(ans, sgt.q(l, r));
            }
            printf("%lld\n", ans);
        }
    }
    return 0;
}