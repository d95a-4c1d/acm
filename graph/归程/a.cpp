#include <cstdio>
#include <vector>
#include <queue>
#include <utility>
using namespace std;
#define mp std::make_pair
#define pr std::pair
#define rd(x) int x; scanf("%d", &x);
#define se second
#define fr first
const int MAXM = 4e5 * 2 + 114;
int nxt[MAXM], to[MAXM], head[MAXM], w[MAXM], d[MAXM], cnt;
void addedge(int u, int v, int weight)
{nxt[++cnt] = head[u];to[cnt] = v, head[u] = cnt; w[cnt] = weight;}
int min(int a, int b){return a < b ? a : b;}
void dij(int s, int p)
{
    priority_queue<pair<int, int>> q;
    static int vis[MAXM];
    vis[s] = 1;
    d[s] = 0;
    q.push(mp(d[s], s));
    while(!q.empty())
    {
        int u = q.top().se;
        q.pop();
        if(vis[u]) continue;
        vis[u] = 1;
        for(int i = head[u]; i; i = nxt[i])
        {
            int v = to[i];
            vis[v] = 1;
            d[v] = min(d[v], d[u] + w[i]);
        }
    }
}

