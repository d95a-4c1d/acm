#include <cstdio>
#include <cctype>
#include <assert.h>
#include <bitset>
#include <algorithm>
#define int long long
#define rep(i, l, r) for (int i = l, i##e = r; i <= i##e; ++i)
#define drep(i, r, l) for (int i = r, i##e = l; i >= i##e; --i)
#define fore(u, v) for (int i = head[u], v; v = e[i].to, i; i = e[i].nxt)
using namespace std;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, SIZE, stdin), p1 == p2) ? EOF : *p1++)
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while (!isdigit(ch))
            ch = gc();
        while (isdigit(ch))
            x = 10 * x + ch - '0', ch = gc();
        return x;
    }
}
using FR::rd;

const int MAXM = 5e4 + 5;
const int MAXN = 1e4 + 5;

struct edge
{
    int to, nxt;
} e[4 * MAXM];
int head[MAXN], cnt;
void add(int u, int v)
{
    e[++cnt].nxt = head[u];
    head[u] = cnt;
    e[cnt].to = v;
}
int head2[MAXN];
void add2(int u, int v)
{
    e[++cnt].nxt = head2[u];
    head2[u] = cnt;
    e[cnt].to = v;
}

int n, m, u, v, tot, a, b;

int id[MAXN];
int low[MAXN], dfn[MAXN], tm;
int stk[MAXN], *top = stk;
void tarjan(int u)
{
    low[u] = dfn[u] = ++tm;
    *top++ = u;
    fore(u, v)
        if (!dfn[v]) tarjan(v), low[u] = min(low[u], dfn[v]);
        else low[u] = min(low[u], low[v]);
    if (low[u] == dfn[u]) while (*top != u) id[*--top] = u;
}

int fa[20][MAXN], deep[MAXN];
void gen(int u, int p)
{
    fore(u, v) if (v != p && id[u] != id[v])
        add2(id[u], id[v]), add2(id[v], id[u]), gen(v, u);
}

void LCAinit(int u, int p)
{
    fa[u][0] = p, deep[u] = deep[p] + 1;
    fore(u, v) if (id[u] != id[v]) LCAinit(v, u);
    rep(k, 1, 19) fa[u][k] = fa[fa[u][k - 1]][k - 1];
}

int LCA(int x, int y)
{
    if (deep[x] < deep[y]) swap(x, y);
    drep(k, 19, 0) if (deep[fa[x][k]] <= deep[y]) x = fa[x][k];
    if (x == y) return x;
    drep(k, 19, 0) if (fa[x][k] != fa[y][k]) x = fa[x][k], y = fa[y][k];
    return fa[x][0];
}

void _print(int x)
{
    if(!x) return;
    _print(x >> 1);
    putchar('0' + (x & 1));
}

void print(int x)
{
    if(!x) putchar('0');
    else _print(x);
    putchar('\n');
}

signed main(void)
{
    n = rd(), m = rd();
    rep(i, 1, m) u = rd(), v = rd(), add(u, v), add(v, u);
    tarjan(1), gen(1, 1), LCAinit(1, 1), tot = rd();
    rep(i, 1, tot) a = id[rd()], b = id[rd()], print(deep[a] + deep[b] - 2 * deep[LCA(a, b)] + 1);
}