#include <cstdio>
#include <cstring>
#include <queue>
#include <utility>
using namespace std;
#define pr pair<int, int>
#define mp makepair
const int MAXN = 1e6 + 114;

int pri[MAXN], cnt;
void genpri(void)
{
    static int vis[MAXN];
    for(int i = 2; i < MAXN; i++)
    {
        if(!vis[i]) pri[++cnt] = i;
        for(int j = 1; j <= cnt; j++)
        {
            if(i * pri[j] >= MAXN) break;
            vis[i * pri[j]] = 1;
            if(i % pri[j] == 0) break;
        }
    }
}

int dij(int t)
{
    static int d[MAXN];
    static int vis[MAXN];
    memset(d, 0x3f, sizeof d);
    d[1] = 0;
    priority_queue<pr> q;
    q.push({-d[1], 1});
    while(!q.empty())
    {
        int u = q.top().second;
        q.pop();
        if(vis[u]) continue;
        if(u == t) break;
        vis[u] = 1;
        for(int j = 1; j <= cnt; j++)
        {
            int v = u * pri[j];
            if(v >= MAXN) break;
            if(d[v] > d[u] + pri[j]) d[v] = d[u] + pri[j];
            if(!vis[v]) q.push({-d[v], v});
        }
        if(u < 1) continue; 
        int v = u - 1;
        if(v >= MAXN) break;
        if(d[v] > d[u] + 1) d[v] = d[u] + 1;
        if(!vis[v]) q.push({-d[v], v});
    }
    return d[t];
}

int main(void)
{
    genpri();
    int n;
    scanf("%d", &n);
    printf("%d", dij(n));
    return 0;
}