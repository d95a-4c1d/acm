#include <cstdio>
#include <cctype>
#define fore(i, u) for(edge *i = head[u]; i; i = i->nxt)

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

struct edge
{
    int to, val;
    edge *nxt;
} e[MAXM], *head[MAXN], *top = e;

void add(int u, int v, int w)
{
    *top = {v, w, head[u]};
    head[u] = top++;
}

int n, D, sz[MAXN], len[MAXN];
long long ans;

void predfs1(int u, int fa)
{
    int maxx = 0;
    fore(i, u)
    {
        int v = i->to;
        if(v == fa) continue;
        dfs(v, u);
    }
}

void dfs(int u, int fa)
{
    sz[u] = 1;
    fore(i, u)
    {
        int v = i->to;
        if(v == fa) continue;
        dfs(v, u);
        sz[u] += sz[v];
        if(sz[u] <= 1 && sz[v] <= 1 && i->val < D)
            ans -= D - i->val;
    }
}

int main(void)
{
    n = rd(), D = rd();
    for(int i = 2; i <= n; ++i)
    {
        int u = rd(), v = rd(), w = rd();
        add(u, v, w), add(v, u, w);
    }
    dfs(1, 1);
}