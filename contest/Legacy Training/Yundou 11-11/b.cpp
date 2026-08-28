#include <cstdio>
#include <cstring>
#include <algorithm>
#define int long long
using namespace std;

const int P = 1000000007;

const int MAXN = 2e3 + 5;
const int MAXM = MAXN * MAXN;

struct edge
{
    int to, dis;
    edge *nxt;
} e[MAXM], *head[MAXN], *top = e;
void add(int u, int v, int w)
{
    *top = {v, w, head[u]};
    head[u] = top++;
}

short col[MAXN];
int lim;
bool dfs(int u)
{
    for(edge *i = head[u]; i; i = i->nxt)
        if(i->dis > lim)
        {
            if(!col[i->to])
            {
                col[i->to] = col[u] ^ 3;
                if(!dfs(i->to)) return false;
            }
            else if(col[i->to] == col[u]) return false;
        }
    return true;
}

int n, a[MAXN];
bool judge(int x)
{
    memset(col, 0, sizeof(int) * n + 5);
    for(int i = 1; i <= n; ++i)
        if(!col[i] && (col[i] = 1) && !dfs(i)) return false;
    return true;
}

int qpow(int x, int k)
{
    int res = 1, tmp = x;
    while(k)
    {
        if(k & 1) res = res * tmp % P;
        tmp = tmp * tmp % P, k >>= 1;
    }
    return res;
}

int weight(int a, int b)
{
    return min(qpow(a, b), qpow(b, a));
}

signed main(void)
{
    scanf("%lld", &n);
    for(int i = 1; i <= n; ++i) scanf("%lld", a + i);
    for(int i = 1; i <= n; ++i)
        for(int j = 1; j <= n; ++j)
            if(i != j) add(i, j, weight(a[i], a[j]));
    int l = 1, r = P - 1;
    while(l < r)
    {
        int m = (l + r) / 2;
        judge(m) ? r = m : l = m + 1;
    }
    return printf("%lld\n", l), 0;
}