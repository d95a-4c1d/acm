#include <cstdio>
#include <cctype>
#include <algorithm>
#include <utility>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define fore(u, v) int v;for(edge *i = head[u]; i && (v = i->to); i = i->nxt)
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

const int MAXM = 5e6 + 5;
const int MAXN = 5e6 + 5;
const int mod = 998244353;

int n, m, s, p;

struct edge
{
    int to;
    edge *nxt;
} e[MAXM], *top = e, *head[MAXN], none = {0, nullptr};

int in[MAXN];
void add(int u, int v)
{
    *top = {v, head[u]};
    ++in[v], head[u] = top++;
}

bool vis[MAXN];
int val[MAXN], dbg[MAXN], sum;
edge *col[MAXN] = {nullptr};
pair<int, int> que[MAXN], *front = que, *back = que - 1;
void topu(void)
{
    *++back = {s, 0};
    while(front <= back)
    {
        int u = front->first, t = front++->second;
        if(vis[u]) continue;
        vis[u] = true;
        val[u] = p - t;
        if(col[u] && col[u] != &none) sum += val[col[u]->to];//, dbg[u] = val[col[u]->to];
        // else dbg[u] = 0;
        fore(u, v)
        {
            edge *te = col[u] && col[u] != &none ? col[u] : i;
            if(!col[v]) col[v] = te;
            else if(col[v] != col[u]) col[v] = &none;
            if(--in[v] == 0) *++back = {v, t + 1};
        }
    }
}

int qpow(int x, int k = mod - 2)
{
    int tmp = x, res = 1;
    while(k)
    {
        if(k & 1) res = 1ll * res * tmp % mod;
        tmp = 1ll * tmp * tmp % mod;
        k >>= 1;
    }
    return res;
}

int main(void)
{
    n = rd(), m = rd(), s = rd(), p = rd();
    rep(i, 1, m)
    {
        int u = rd(), v = rd();
        add(u, v);
    }
    topu();
    // rep(i, 1, n) printf("%lld ", dbg[i]); printf("\n");
    return printf("%lld\n", 1ll * sum * qpow(n) % mod), 0;
}