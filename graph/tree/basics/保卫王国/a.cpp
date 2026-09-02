#include <cstdio>
#include <cctype>
#include <cstring>
#include <tuple>
#include <array>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0, ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
    string rs(void)
    {
        string x;
        char ch = gc();
        while(!isalpha(ch)) ch = gc();
        while(isalpha(ch)) x += ch, ch = gc();
        return x;
    }
} using FR::rd; using FR::rs;

const int INF = 0x3f3f3f3f;

struct graph
{
    int n;
    vector<int> p;
    vector<vector<int>> e;
    graph(int _n) : n(_n), p(_n + 1), e(_n + 1) {}
    void add(int u, int v){e[u].push_back(v);}
};

struct hld
{
    const graph &g;
    int tm;
    vector<array<int, 2>> f, w;
    vector<int> dfn, dep, top, tail, sz, mx, fa;
    void dfs1(int u, int p)
    {
        fa[u] = p, sz[u] = 1, dep[u] = dep[p] + 1, mx[u] = 0;
        for(int v : g.e[u]) if(v != p)
        {
            dfs1(v, u), sz[u] += sz[v];
            if(sz[v] > sz[mx[u]]) mx[u] = v;
        }
    }
    void dfs2(int u, int _top)
    {
        dfn[u] = ++tm, top[u] = _top;
        f[u][0] = 0, f[u][1] = g.p[u];
        if(mx[u]) dfs2(mx[u], _top);
        else tail[_top] = u;
        for(int v : g.e[u])
            if(v != fa[u] && v != mx[u])
                dfs2(v, v),
                f[u][0] += f[v][1],
                f[u][1] += min(f[v][0], f[v][1]);
        w[dfn[u]] = f[u];
    }
    hld(const graph &_g, int rt) :
        g(_g), tm(0), f(_g.n + 1), w(_g.n + 1),
        dfn(_g.n + 1), dep(_g.n + 1),
        top(_g.n + 1), tail(_g.n + 1),
        sz(_g.n + 1), mx(_g.n + 1), fa(_g.n + 1)
    {dfs1(rt, 0), dfs2(rt, rt);}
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

struct reg
{
    array<array<int, 2>, 2> f;
    reg (void) : f({INF}) {}
    bool exist(void) const {return f[0][0] != INF;}
    reg (array<int, 2> g) : f({INF})
    {
        f[0][0] = g[0], f[1][1] = g[1];
    }
    reg operator+(const reg &x) const
    {
        reg r;
        if(!exist()) return x;
        if(!x.exist()) return *this;
        for(int i : {0, 1})
            for(int j : {0, 1})
                r.f[i][j] = min({
                    f[i][1] + x.f[0][j],
                    f[i][0] + x.f[1][j],
                    f[i][1] + x.f[1][j]
                });
        return r;
    }
};

struct nd
{
    nd *ls, *rs;
    int l, r;
    reg info;
    void pull(void) { if(ls && rs) info = ls->info + rs->info; }
    reg q(int ql, int qr)
    {
        if(qr < l || r < ql) return reg();
        if(ql <= l && r <= qr) return info;
        return ls->q(ql, qr) + rs->q(ql, qr);
    }
    void q(int i, array<int, 2> g)
    {
        if(i < l || r < i) return;
        if(i <= l && r <= i) info = reg(g);
        else ls->q(i, g), rs->q(i, g), pull();
    }
    nd(const vector<array<int, 2>> &g, int l, int r)
    {
        if(l == r) info = reg(g[l]);
        else
        {
            int m = (l + r) / 2;
            ls = new nd(g, l, m);
            rs = new nd(g, m + 1, r);
            pull();
        }
    }
};

int main(void)
{
    int n, m, typ;
}