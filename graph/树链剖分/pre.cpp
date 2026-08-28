#include <cstdio>
#include <cctype>
#include <algorithm>
#include <functional>
using namespace std;
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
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

const int MAXN = 1e5 + 5;
const int MAXM = 2 * MAXN;

input int N, M, R, P, W[MAXN];
shared int w[MAXN];

namespace tree
{
    struct edge
    {
        int to;
        edge *nxt;
    } e[MAXM], *head[MAXN], *top = e;
    void add(int u, int v){*top = {v, head[u]}, head[u] = top++;}
    int d[MAXN], fa[MAXN], sz[MAXN], mx[MAXN];
    void dfs1(int u, int p)
    {
        sz[u] = 1, fa[u] = p, d[u] = d[p] + 1;
        for(edge *i = head[u]; i; i = i->nxt)
        {
            int v = i->to;
            if(v == p) continue;
            dfs1(v, u), sz[u] += sz[v];
            if(sz[v] > sz[mx[u]]) mx[u] = v;
        }
    }
    int dfn[MAXN], id[MAXN], tm;
    void dfs2(int u, int idf)
    {
        dfn[u] = ++tm, id[u] = idf, w[tm] = W[u];
        if(mx[u]) dfs2(mx[u], idf);
        else return;
        for(edge *i = head[u]; i; i = i->nxt)
        {
            int v = i->to;
            if(v == fa[u] || v == mx[u]) continue;
            dfs2(v, v);
        }
    }
    void init(int root)
    {
        rep(i, 2, N)
        {
            int u = rd(), v = rd();
            add(u, v), add(v, u);
        }
        dfs1(root, 0), dfs2(root, root);
    }
}// using namespace tree;

namespace seg
{
    struct nd
    {
        nd *ls, *rs;
        int l, r, sum, tag;
        void f(int k){sum += (r - l + 1) * k, sum %= P;}
        void push(void)
        {
            if(tag)
            {
                ls->tag += tag, rs->tag += tag;
                ls->tag %= P, rs->tag %= P;
                ls->f(tag), rs->f(tag);
            } tag = 0;
        }
        void pull(void) {sum = (ls->sum + rs->sum) % P;}
        int que(int ql, int qr)
        {
            if(ql > qr) swap(ql, qr);
            if(qr < l || r < ql) return 0;
            if(ql <= l && r <= qr) return sum;
            return push(), (ls->que(ql, qr) + rs->que(ql, qr)) % P;
        }
        void mdfy(int ql, int qr, int k)
        {
            if(ql > qr) swap(ql, qr);
            if(qr < l || r < ql) return;
            if(ql <= l && r <= qr) return tag += k, f(k);
            return push(), ls->mdfy(ql, qr, k), rs->mdfy(ql, qr, k), pull();
        }
    } pool[4*MAXN], *root = pool, *top = pool;
    int *a, n;
    nd *newnd(void) {return ++top;}
    void init(int *arr, int len)
    {
        a = arr, n = len;
        function<void(nd*, int, int)> build =
        [&build](nd *m, int l, int r) -> void
        {
            m->l = l, m->r = r;
            if(l == r) return m->sum = a[l] % P, void();
            int mid = (l + r) / 2;
            m->ls = newnd(), m->rs = newnd();
            build(m->ls, l, mid);
            build(m->rs, mid + 1, r);
            m->pull();
        };
        build(root, 1, n);
    }
    void mdfy(int ql, int qr, int k) {root->mdfy(ql, qr, k);}
    int que(int ql, int qr) {return root->que(ql, qr);}
}// using namespace seg;

namespace sol
{
    using namespace tree;
    int queue(int x, int y)
    {
        int ans = 0;
        while(id[x] != id[y])
        {
            if(d[id[x]] < d[id[y]]) swap(x, y);
            ans += seg::que(dfn[x], dfn[id[x]]);
            ans %= P, x = fa[id[x]];
        }
        return (ans + seg::que(dfn[x], dfn[y])) % P;
    }
    void modify(int x, int y, int k)
    {
        k %= P;
        while(id[x] != id[y])
        {
            if(d[id[x]] < d[id[y]]) swap(x, y);
            seg::mdfy(dfn[x], dfn[id[x]], k);
            x = fa[id[x]];
        }
        seg::mdfy(dfn[x], dfn[y], k);
    }
    int size(int x){return seg::que(dfn[x], dfn[x] + sz[x] - 1);}
    void addson(int x, int k){return seg::mdfy(dfn[x], dfn[x] + sz[x] - 1, k % P);}
}

int main(void)
{
    N = rd(), M = rd(), R = rd(), P = rd();
    rep(i, 1, N) W[i] = rd();
    tree::init(R), seg::init(w, N);
    rep(i, 1, M)
    {
        int op = rd(), x, y, z;
        switch (op)
        {
        case 1: x = rd(), y = rd(), z = rd(), sol::modify(x, y, z); break;
        case 2: x = rd(), y = rd(), printf("%d\n", sol::queue(x, y)); break;
        case 3: x = rd(), z = rd(), sol::addson(x, z); break;
        case 4: x = rd(), printf("%d\n", sol::size(x)); break;
        }
    }
    return 0;
}