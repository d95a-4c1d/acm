#include <cstdio>
#include <cstring>
#include <queue>
#include <vector>
#include <utility>
#define int long long
using namespace std;
/*
* n <= 20
* m <= 200
* k <= 500
* t <= 200
*/

const int MAXN = 20*4 + 5;
const int MAXM = 200*4 + 5;
const int MAXT = 200 + 5;

struct edge
{
    int to, dis;
    edge *nxt;
} e[MAXM], *head[MAXN], *top = e;
void add(int u, int v, int w)
{
    *top = edge{v, w, head[u]};
    head[u] = top++;
}

int t, n, K, m;
vector<pair<int, int>> blk[MAXN];

int dij(int ql, int qr)
{
    static int d[MAXN];
    static bool vis[MAXN];
    for(int i = 1; i <= n; ++i) d[i] = 0x3f3f3f3f;
    memset(vis, false, sizeof vis);
    priority_queue<pair<int, int>> q;
    q.push({0, 1}), d[1] = 0;
    while(!q.empty())
    {
        int u = q.top().second;
        q.pop();
        if(vis[u]) continue;
        bool flag = false;
        for(auto i : blk[u])
            if(!(qr < i.first || i.second < ql))
            {
                flag = true;
                break;
            }
        if(flag) continue;
        vis[u] = true;
        for(edge *i = head[u]; i; i = i->nxt)
        {
            int v = i->to, w = i->dis;
            if(d[u] + w < d[v])
                d[v] = d[u] + w,
                q.push({-d[v], v});
        }
    }
    return d[n];
}

int cost[MAXT][MAXT];
void gencost(void)
{
    for(int l = 1; l <= t; ++l)
        for(int r = l; r <= t; ++r)
            cost[l][r] = dij(l, r);
}

int f[MAXT][MAXT];
int dp(void)
{
    memset(f, 0x3f, sizeof f);
    for(int j = 1; j <= t; ++j) f[1][j] = j * cost[1][j];
    for(int i = 2; i <= t; ++i)
        for(int j = i; j <= t; ++j)
            for(int k = i - 1; k < j; ++k)
                f[i][j] = min(f[i][j], f[i-1][k] + (j - k) * cost[k+1][j] + K);
    int ans = 0x3f3f3f3f3f3f3f3f;
    for(int i = 1; i <= t; ++i)
        ans = min(ans, f[i][t]);
    return ans;
}

signed main(void)
{
    scanf("%lld%lld%lld%lld", &t, &n, &K, &m);
    for(int i = 1; i <= m; ++i)
    {
        int u, v, w;
        scanf("%lld%lld%lld", &u, &v, &w);
        add(u, v, w), add(v, u, w);
    }
    int d; scanf("%lld", &d);
    for(int i = 1; i <= d; ++i)
    {
        int p, a, b;
        scanf("%lld%lld%lld", &p, &a, &b);
        blk[p].push_back({a, b});
    }
    gencost();
    printf("%lld\n", dp());
    return 0;
}