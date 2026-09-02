#include <cstdio>
#include <cctype>
#include <vector>
#include <utility>
#include <algorithm>
#include <functional>
using namespace std;
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define forv(u, v) int v; for(edge *i = hd[u]; i; i = i->nxt)
#define shared
#define input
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

const int MAXN = 2e5 + 5;
const int MAXM = 2 * MAXN;
const int INF = 0x3f3f3f3f;

// Inputs
int n, m;
vector<tuple<int, int, int>> edgs;

// On tree ; On seg_tree
int a[MAXN], b[MAXN];

struct edge
{
    int to, w;
    edge *nxt;
} e[MAXM], *hd[MAXN], *sp = e;

void add(int u, int v, int w){*sp = {v, w, hd[u]},hd[u]=sp++;}

int fa[MAXN], sz[MAXN], mx[MAXN];
void dfs1(int u, int p)
{
    sz[u] = 1, fa[u] = p;
    forv(u, v) if(v != p)
        dfs1(v, u), sz[u] += sz[v], sz[v] > sz[mx[u]] && (mx[u] = v);
}

int dfn[MAXN], top[MAXN], tm;
void dfs2(int u, int p_top)
{
    top[u] = p_top, dfn[u] = ++tm, b[tm] = a[u];
    dfs2(mx[u], p_top);
    forv(u, v) if(v != fa[u] && v != mx[u]) dfs2(v, v);
}

struct reg
{
    int sum, minn, maxx;
    reg(void) : sum(0), minn(INF), maxx(-INF){}
    reg(int a) : sum(a), minn(a), maxx(a){}
    reg(int a, int b, int c) : sum(a), minn(b), maxx(c){}
    void f1(void)
    {
        sum *= -1;
        minn *= -1, maxx *= -1;
        swap(minn, maxx);
    }
    void f2(int k) // Only Leaf node!!!
    {
        sum += k;
        minn = maxx = sum;
    }
    reg operator + (const reg &x) const
    {
        return reg(sum + x.sum, min(minn, x.minn), max(maxx, x.maxx));
    }
};

struct nd
{
    nd *ls, *rs;
    int l, r, tag;
    reg info;
    void push(void)
    {
        if(tag)
        {
            ls->info.f1(), rs->info.f1();
            ls->tag ^= 1, rs->tag ^= 1;
        } tag = 0;
    }
    void pull(void)
    {
        info = ls->info + rs->info;
    }
    reg que(int ql, int qr)
    {
        if(qr < l || r < ql) return reg();
        if(ql <= l && r <= qr) return info;
        return push(), ls->que(ql, qr) + rs->que(ql, qr);
    }
    void mdfy1(int ql, int qr)
    {
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr) return tag ^= 1, info.f1();
        return push(), ls->mdfy1(ql, qr), rs->mdfy1(ql, qr), pull();
    }
    void mdfy2(int i, int k)
    {
        if(i < l || r < i) return;
        if(l == r && l == i) return tag ^= 1, info.f2(k);
        return push(), ls->mdfy2(i, k), rs->mdfy2(i, k), pull();
    }
    nd *build(int, int);
} pool[MAXN];

nd *newnd(void){static nd* top = pool; return top++;}
nd* nd::build(int ql, int qr)
{
    l = ql, r = qr;
    if(l == r) return info = reg(b[l]), this;
    int m = (l + r) / 2;
    ls = newnd()->build(l, m);
    rs = newnd()->build(m + 1, r);
    pull();
}

