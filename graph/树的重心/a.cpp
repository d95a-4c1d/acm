#include <cstdio>
#include <cctype>
#include <cstring>
#include <algorithm>
#define fore(u, v) int v;for(edge *i = head[u]; i && (v = i->to); i = i->nxt)
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    char gc(void) {return p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++;}
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

struct solution
{
    const static int MAXN = 3e5 + 5;

    int n;
    long long ans;

    struct edge
    {
        int to;edge *nxt;
    } e[2*MAXN], *head[MAXN], *top;
    void add(int u, int v)
    {
        *top = {v, head[u]};
        head[u] = top++;
    }

    int sz[MAXN], fa[MAXN], mx[MAXN], id[MAXN], g[MAXN], root, tm;
    void dfs1(int u, int p = 0)
    {
        id[u] = ++tm, fa[u] = p, sz[u] = 1, mx[u] = 0;
        fore(u, v) if(v != p)
        {
            dfs1(v, u), sz[u] += sz[v];
            if(!mx[u] || sz[v] > sz[mx[u]]) mx[u] = v;
        }
        if(2 * sz[u] > n) root = u;
    }

    int pull(int &u, int n)
    {
        while(2 * sz[u] < n) u = fa[u];
        return 2 * sz[u] > n ? u : u + fa[u];
    }

    int push(int &u, int n)
    {
        while(2 * sz[u] >= n) u = mx[u];
        return 2 * sz[u] < n ? u : u + fa[u];
    }

    void dfs2(int u)
    {
        fore(u, v) if(v != fa[u]) dfs2(v);
        if(u != root) ans += mx[u] ? pull(g[u] = g[mx[u]], sz[u]) : g[u] = u;
    }

    int gx[MAXN], gy[MAXN];
    solution(void)
    {
        n = rd(), ans = tm = 0;
        dfs1(1), dfs2(root);
        int _mx = 0;
        fore(root, v) v != mx[root] && sz[v] > sz[_mx] && (_mx = v);
        int x = root, y = _mx, l = id[mx[root]], r = l + sz[mx[root]];
        rep(k, 1, n - 1) gx[k] = push(x, n - k);
        gx[n] = 0;
        int mn = n - 2 * sz[_mx];
        fill(gy + 1, gy + mn, root);
        rep(k, mn, n - 1) gy[k] = push(y, n - k);
        rep(i, 1, n) ans += l <= i && i < r ? gy[sz[i]] : gx[sz[i]];
        printf("%lld\n", ans);
    }
};

int main(void)
{
    int T = rd();
    while(T--)
    {
        solution *s = new solution;
        delete s;
    }
    return 0;
}