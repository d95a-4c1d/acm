#include <cstdio>
#include <cctype>
#include <utility>
#define fore(u, v) int v;for(edge *i = head[u]; i && (v = i->to); i = i->nxt)
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define drep(i, r, l) for(int i = r, i##e = l; i >= i##e; --i)
#define qmin(a, b) (b < a && (a = b))
#define qmax(a, b) (a < b && (a = b))
#define pr pair<int, int>
#define mp make_pair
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
const int INF  = 0x3f3f3f3f;

struct edge
{
    int to;
    edge *nxt;
} e[MAXM], *head[MAXN], *top = e;
void add(int u, int v){*top = {v, head[u]}, head[u] = top++;}

int n, m, k, ans, f[MAXN][22];
void dfs(int u, int fa)
{
    fore(u, v) if(v != fa) dfs(v, u);
    f[u][0] = 1;
    int cost = (f[u][k] + m - 1) / m;
    ans += cost;
    int val = cost * m;
    drep(j, k, 0)
    {
        val -= f[u][j], f[u][j] = 0;
        if(val <= 0)
        {
            f[u][j] -= val;
            break;
        }
    }
    rep(j, 0, k - 1) f[fa][j+1] += f[u][j];
}

int main(void)
{
    n = rd(), m = rd(), k = rd();
    rep(i, 2, n)
    {
        int u = rd(), v = rd();
        add(u, v), add(v, u);
    }
    dfs(1, 0);
    int cst = 0;
    rep(j, 0, k) cst += f[0][j];
    cst = (cst + m - 1) / m;
    ans += cst;
    return printf("%d\n", ans), 0;
}