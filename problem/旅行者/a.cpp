#include <cstdio>
#include <cstring>
#include <queue>
#include <vector>
#include <utility>
#include <assert.h>

const int MAXM = 5e6 + 114, MAXN = 1e5 + 114, INF = 0x3f3f3f3f;
int head[MAXM], nxt[MAXM], to[MAXM], weight[MAXM], deleted[MAXM], cnt;
int n, m, k;
std::vector<int> key;
int min(int a, int b){ return a < b ? a : b;}
void addedge(int u, int v, int w)
{
    nxt[++cnt] = head[u];
    weight[cnt] = w;
    to[cnt] = v;
    head[u] = cnt;
}

std::vector<int> gc;
void addtmpedge(int u, int v, int w)
{
    nxt[++cnt] = head[u];
    weight[cnt] = w;
    to[cnt] = v;
    head[u] = cnt;
    gc.push_back(cnt);
}
void cleartmp(void)
{
    for(int i : gc) deleted[i] = 1;
    gc.clear();
}

int dij(int s, int t)
{
    static int d[MAXN], vis[MAXN];
    std::priority_queue<std::pair<int, int>> q;
    memset(d, INF, sizeof d), memset(vis, 0, sizeof vis);
    d[s] = 0;
    q.push({-d[s], s});
    while(!q.empty())
    {
        int u = q.top().second;
        // printf("%d ", u);
        q.pop();
        if(vis[u]) continue;
        vis[u] = 1;
        for(int i = head[u]; i; i = nxt[i])
        {
            if(deleted[i]) continue;
            if(d[to[i]] > d[u] + weight[i]) d[to[i]] = d[u] + weight[i];
            if(!vis[to[i]]) q.push({-d[to[i]], to[i]});
        }
    }
    //if(d[t] == 0) printf("Ô­Éñ£¬Æô¶¯£¡(%d -> %d)\n", s, t);
    return d[t];
}

int solve(void)
{
    int ans = INF;
    int s = n + 1;
    int t = n + 2;
    for(int i = 0; (1 << i) < n; i++)
    {
        for(int j : key)
        {
            if(j & (1 << i)) addtmpedge(s, j, 0), addtmpedge(j, s, 0);
            else addtmpedge(j, t, 0), addtmpedge(t, j, 0);
        }
        ans = min(dij(s, t), ans);
        ans = min(dij(t, s), ans);
        cleartmp();
    }
    return ans;
}

void init(void)
{
    memset(head, 0, sizeof head);
    memset(nxt, 0, sizeof nxt);
    memset(to, 0, sizeof to);
    memset(weight, 0, sizeof weight);
    memset(deleted, 0, sizeof deleted);
    key.clear();
    cnt = 0;
}

int main(void)
{
    int T; scanf("%d", &T);
    while(T--)
    {
        init();
        scanf("%d%d%d", &n, &m, &k);
        for(int i = 1; i <= m; i++)
        {
            int u, v, w;
            scanf("%d%d%d", &u, &v, &w);
            addedge(u, v, w);
        }
        for(int i = 1; i <= k; i++)
        {
            int p;
            scanf("%d", &p);
            key.push_back(p);
        }
        printf("%d\n", solve());
    }
    return 0;
}