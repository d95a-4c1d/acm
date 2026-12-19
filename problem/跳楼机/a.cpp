#include <cstdio>
#include <queue>
#include <utility>
#include <cstring>
typedef long long ll;
const int MAXN = 1e5 + 114, INF = 0x7f7f7f7f;
char vis[MAXN];
ll d[MAXN];
int main(void)
{
    ll h, x, y, z;
    scanf("%lld%lld%lld%lld", &h, &x, &y, &z);
    if(x == 1 || y == 1 || z == 1) return printf("%lld", h), 0;
    std::priority_queue<std::pair<ll, int>> q;
    memset(d, INF, sizeof d);
    d[1] = 1;
    q.push({-d[1], 1});
    while(!q.empty())
    {
        int u = q.top().second;
        q.pop();
        if(vis[u]) continue;
        vis[u] = 1;
        int v1 = (u + y) % x, v2 = (u + z) % x, w1 = y, w2 = z;
        if(d[v1] > d[u] + w1) d[v1] = d[u] + w1;
        if(!vis[v1]) q.push({-d[v1], v1});
        if(d[v2] > d[u] + w2) d[v2] = d[u] + w2;
        if(!vis[v2]) q.push({-d[v2], v2});
    }
    ll ans = 0;
    for(int i = 0; i < x; i++) if(d[i] != INF && d[i] <= h)
        ans += (h - d[i]) / x + 1;
    return printf("%lld", ans), 0;
}