#include <assert.h>
#include <cstdio>
#include <cctype>
#include <string>
#include <vector>
#include <deque>
#include <stack>
#include <algorithm>
#include <functional>
using namespace std;

const int MAXN = 1e5 + 5;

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
    string rdstr(void)
    {
        string x = "";
        char ch = gc();
        while(!isalpha(ch)) ch = gc();
        while(isalpha(ch)) x += ch, ch = gc();
        return x;
    }
}
using FR::rd;
using FR::rdstr;

struct reg{
    int l, r, sum, maxx;
    reg(void) : l(0), r(0), sum(0), maxx(0) {}
    reg(int _l, int _r) : l(_l), r(_r), sum(0), maxx(0) {if(l > r) swap(l, r);}
    reg(int _l, int _r, int _sum, int _maxx) : l(_l), r(_r), sum(_sum), maxx(_maxx) {}
    reg operator + (const reg &x) const { return {l, x.r, sum + x.sum, max(maxx, x.maxx)}; }
    reg operator += (const reg &x) { return *this = *this + x;}
    reg operator + (int x) const { return {l, r, sum + x, maxx + x}; }
    reg operator += (int x) { return *this = *this + x;}
    int len(void) {return r - l + 1;}
    reg lm(void) {return reg(l, (l + r) / 2);}
    reg mr(void) {return reg((l + r) / 2 + 1, r);}
    void clear(void) {sum = 0, maxx = 0;}
    bool empty(void) {return sum == 0 && maxx == 0;}
    bool in(reg re) {return re.l <= l && r <= re.r;}
    bool out(reg re) {return re.r < l || r < re.l;}
};

struct graph
{
    int n, m;
    vector<int> w, c;
    vector<vector<int>> e;
    void add(int u, int v) {e[u].push_back(v);}
    graph(int _n, int _m) : n(_n), m(_m), w(_n + 1), c(_n + 1), e(_n + 1)
    {
        for(int i = 1; i <= n; ++i) w[i] = rd(), c[i] = rd();
        for(int i = 1; i <= m; ++i)
        {
            int u = rd(), v = rd();
            add(u, v), add(v, u);
        }
    }
};

struct hld
{
    const graph &g;
    int tm;
    vector<int> dfn, top, dep, sz, fa, mx;
    void dfs1(int u, int p)
    {
        mx[u] = 0, sz[u] = 1, fa[u] = p, dep[u] = dep[p] + 1;
        for(int v : g.e[u]) if(v != p)
        {
            dfs1(v, u), sz[u] += sz[v];
            if(sz[v] > sz[mx[u]]) mx[u] = v;
        }
    }
    void dfs2(int u, int _top)
    {
        top[u] = _top, dfn[u] = ++tm;
        if(mx[u]) dfs2(mx[u], _top);
        for(int v : g.e[u])
            if(v != fa[u] && v != mx[u]) dfs2(v, v);
    }
    hld(const graph &_g, int rt) :
        g(_g), tm(0),
        dfn(_g.n + 1),
        top(_g.n + 1),
        dep(_g.n + 1),
        sz(_g.n + 1),
        fa(_g.n + 1),
        mx(_g.n + 1)
    { dfs1(rt, 0), dfs2(rt, rt); }
    vector<reg> path(int x, int y)
    {
        vector<reg> res;
        for(; top[x] != top[y]; x = fa[top[x]])
        {
            if(dep[top[x]] < dep[top[y]]) swap(x, y);
            res.push_back(reg(dfn[x], dfn[top[x]]));
        }
        res.push_back(reg(dfn[x], dfn[y]));
        return res;
    }
    reg id(int x) {return reg(dfn[x], dfn[x]);}
};

struct nd;
nd * newnd(reg re);
void delnd(nd *p);

struct nd
{
    nd *ls, *rs;
    reg rg;
    nd(reg re) :
        ls(nullptr), rs(nullptr),
        rg(re) {}
    ~nd(void) {delnd(ls), delnd(rs);}
    void push(void)
    {
        if(rg.len() == 1) return;
        if(!ls) ls = newnd(rg.lm());
        if(!rs) rs = newnd(rg.mr());
    }
    void pull(void)
    {
        if(rg.len() == 1) return;
        rg.clear();
        if(ls) rg += ls->rg;
        if(rs) rg += rs->rg;
        if(ls->rg.empty()) delnd(ls), ls = nullptr;
        if(rs->rg.empty()) delnd(rs), rs = nullptr;
    }
    reg q(reg re)
    {
        if(rg.out(re)) return reg();
        if(rg.in(re)) return rg;
        return push(), ls->q(re) + rs->q(re);
    }
    void q(reg re, int k)
    {
        if(rg.out(re)) return;
        if(rg.in(re)) rg += k;
        else push(), ls->q(re, k), rs->q(re, k), pull();
    }
};

stack<nd*> gc;
stack<nd> pool;
nd * newnd(reg re)
{
    nd * res;
    if(gc.empty()) pool.push(nd(re)), res = &pool.top();
    else res = gc.top(), gc.pop(), *res = nd(re);
    return res;
}
void delnd(nd *p)
{
    if(p != nullptr) gc.push(p);
}

int main(void)
{
    int N = rd(), Q = rd();
    graph g(N, N - 1);
    hld tp(g, 1);
    vector<nd> mp(MAXN, reg(1, N));
    for(int i = 1; i <= N; ++i)
    {
        int c = g.c[i], w = g.w[i];
        mp[c].q(tp.id(i), w);
    }
    while(Q--)
    {
        string op = rdstr();
        int x = rd(), y = rd();
        if(op == "CC")
        {
            mp[g.c[x]].q(tp.id(x), -g.w[x]);
            g.c[x] = y;
            mp[g.c[x]].q(tp.id(x), +g.w[x]);
        }
        else if(op == "CW")
        {
            mp[g.c[x]].q(tp.id(x), y - g.w[x]);
            g.w[x] = y;
        }
        else if(op == "QS")
        {
            vector<reg> que = tp.path(x, y);
            reg ans;
            for(auto i : que) ans += mp[g.c[x]].q(i);
            printf("%d\n", ans.sum);
        }
        else if(op == "QM")
        {
            vector<reg> que = tp.path(x, y);
            reg ans;
            for(auto i : que) ans += mp[g.c[x]].q(i);
            printf("%d\n", ans.maxx);
        }
    }
    return 0;
}
