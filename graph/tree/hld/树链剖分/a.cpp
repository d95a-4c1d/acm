#include <cstdio>
#include <cctype>
#include <cmath>
#include <vector>
#include <algorithm>
#define int long long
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
} using FR::rd;

const int MAXN = 1e5 + 5;
const int MAXM = 2 * MAXN;
int N, M, R, P;

struct reg{
    int l, r;
    reg(int _l, int _r) : l(_l), r(_r) {if(l > r) swap(l, r);}
    reg lm(void) {return reg(l, (l + r) / 2);}
    reg mr(void) {return reg((l + r) / 2 + 1, r);}
    bool in(reg re) {return re.l <= l && r <= re.r;}
    bool out(reg re) {return re.r < l || r < re.l;}
    int len(void) {return r - l + 1;}
};

struct graph
{
    int n, m;
    vector<vector<int>> e;
    vector<int> a;
    void add(int u, int v) {e[u].push_back(v);}
    graph(int _n, int _m) : n(_n), m(_m), e(_n + 1), a(_n + 1)
    {
        for(int i = 1; i <= n; ++i) a[i] = rd();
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
    vector<int> top, dfn, dep, fa, mx, sz, a;
    void dfs1(int u, int p)
    {
        fa[u] = p, sz[u] = 1, mx[u] = 0, dep[u] = dep[p] + 1;
        for(int v : g.e[u]) if(v != p)
        {
            dfs1(v, u), sz[u] += sz[v];
            if(sz[v] > sz[mx[u]]) mx[u] = v;
        }
    }
    void dfs2(int u, int _top)
    {
        top[u] = _top, dfn[u] = ++tm;
        a[tm] = g.a[u];
        if(mx[u]) dfs2(mx[u], _top);
        for(int v : g.e[u])
            if(v != fa[u] && v != mx[u]) dfs2(v, v);
    }
    hld(const graph &_g, int rt) :
        tm(0), g(_g),
        top(_g.n + 1),
        dfn(_g.n + 1),
        dep(_g.n + 1),
        fa(_g.n + 1),
        mx(_g.n + 1),
        sz(_g.n + 1),
        a(_g.n + 1)
    {
        dfs1(rt, 0), dfs2(rt, rt);
    }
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
    reg sub(int u)
    {
        return reg(dfn[u], dfn[u] + sz[u] - 1);
    }
};

struct seg_tree
{
    struct nd
    {
        nd *ls, *rs;
        reg rg;
        int tag, sum;
        nd(reg re) :
            ls(nullptr), rs(nullptr),
            rg(re), tag(0), sum(0) {}
        ~nd(void) {delete ls, delete rs;}
        void f(int k)
        {
            tag += k, sum += rg.len() * k;
            tag %= P, sum %= P;
        }
        void push(void)
        {
            if(rg.l == rg.r) return;
            if(!ls) ls = new nd(rg.lm());
            if(!rs) rs = new nd(rg.mr());
            ls->f(tag), rs->f(tag);
            tag = 0;
        }
        void pull(void) {sum = (ls->sum + rs->sum) % P;}
        void q(reg re, int k)
        {
            if(rg.out(re)) return;
            if(rg.in(re)) return f(k), void();
            push(), ls->q(re, k), rs->q(re, k), pull();
        }
        int q(reg re)
        {
            if(rg.out(re)) return 0;
            if(rg.in(re)) return sum;
            return push(), (ls->q(re) + rs->q(re)) % P;
        }
    } *rt;
    seg_tree(reg re) : rt(new nd(re)) {}
    void q(reg re, int k) {rt->q(re, k);}
    int  q(reg re) {return rt->q(re);}
    void q(const vector<reg> &vec, int k)
    {
        for(auto i : vec) q(i, k);
    }
    int  q(const vector<reg> &vec)
    {
        int sum = 0;
        for(auto i : vec) sum += q(i), sum %= P;
        return sum;
    }
    seg_tree(reg re, const int *a) : rt(new nd(re))
    {
        for(int i = re.l; i <= re.r; ++i) q(reg(i, i), a[i]);
    }
    ~seg_tree(void) {delete rt;}
};

signed main(void)
{
    N = rd(), M = rd(), R = rd(), P = rd();
    graph g(N, N - 1);
    hld tp(g, R);
    seg_tree *t = new seg_tree(reg(1, N), tp.a.data());
    while(M--)
    {
        int op = rd(), x, y, z;
        switch (op)
        {
        case 1:
            x = rd(), y = rd(), z = rd();
            t->q(tp.path(x, y), z);
            break;
        case 2:
            x = rd(), y = rd();
            printf("%lld\n", t->q(tp.path(x, y)));
            break;
        case 3:
            x = rd(), z = rd();
            t->q(tp.sub(x), z);
            break;
        case 4:
            x = rd();
            printf("%lld\n", t->q(tp.sub(x)));
            break;
        }
    }
    delete t;
    return 0;
}