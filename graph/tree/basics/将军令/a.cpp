#include <cstdio>
#include <cctype>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 1e5 + 5;
const int INF = 0x3f3f3f3f;

int n, k;

struct edge
{
    int to;
    edge *nxt;
} e[2*MAXN], *head[MAXN] = {nullptr}, *top = e;

void add(int u, int v)
{
    *top = edge{v, head[u]};
    head[u] = top++;
}

int ans;
int dfs(int u, int fa)
{
    int minn = INF, maxx = -1, tmp = -1;
    for(edge *i = head[u]; i; i = i->nxt) if(i->to != fa)
    {
        tmp = dfs(i->to, u);
        minn = min(minn, tmp);
        maxx = max(maxx, tmp);
    }
    if(tmp == -1) return k + 1;
    if(maxx == 2 * k) return ++ans, 0;
    return minn + maxx < 2 * k ? minn + 1 : maxx + 1;
}

int main(void)
{
    n = rd(), k = rd(), rd();
    if(k == 0) return printf("%d\n", n), 0;
    rep(i, 2, n)
    {
        int u = rd(), v = rd();
        add(u, v), add(v, u);
    }
    if(dfs(1, 0) > k) ++ans;
    return printf("%d\n", ans), 0;
}