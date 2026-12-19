#include <cstdio>
#include <queue>
#include <utility>
#include <cstring>
#include <cfloat>

const int MAXN = 3e4 + 114;
const int MAXM = 6e5 + 114;

int n, m, cnt;
int head[MAXN], nxt[MAXM], to[MAXM];
double w[MAXM];

int min(double a, double b){ return a < b ? a : b;}
int p(int u, int lv){ return u + n*lv;}

void addedge(int u, int v, double wei, int lv_u, int lv_v)
{
    nxt[++cnt] = head[p(u, lv_u)];
    to[cnt] = p(v, lv_v);
    w[cnt] = wei;
    head[p(u, lv_u)] = cnt;
}

double dij(void)
{
    static int vis[MAXN];
    static double d[MAXN];
    // std::priority_queue<std::pair<int, int>> q;
    // for(int i = 1; i <= n*3 +5; i++) d[i] = DBL_MAX;
    // d[1] = 0;
    // q.push({-d[1], 1});
    // while(!q.empty())
    // {
    //     int u = q.top().second;
    //     q.pop();
    //     if(vis[u]) continue;
    //     vis[u] = 1;
    //     for(int i = head[u]; i; i = nxt[i])
    //     {
    //         int v = to[i];
    //         if(d[v] > d[u] + w[i]) d[v] = d[u] + w[i];
    //         if(!vis[v]) q.push({-d[v], v});
    //     }
    // }
    std::queue<int> q;
    for(int i = 1; i <= n*3 +5; i++) d[i] = DBL_MAX;
    d[1] = 0;
    q.push(1);
    while(!q.empty())
    {
        int u = q.front();
        q.pop();
        if(vis[u]) continue;
        vis[u] = 1;
        for(int i = head[u]; i; i = nxt[i])
        {
            int v = to[i];
            if(d[v] > d[u] + w[i]) d[v] = d[u] + w[i];
            if(!vis[v]) q.push(v);
        }
    }
    return min(d[p(n, 0)], min(d[p(n, 1)], d[p(n, 2)]));
}

int main(void)
{
    scanf("%d%d", &n, &m);
    for(int i = 1; i <= m; i++)
    {
        int u, v;
        double we;
        scanf("%d%d%lf", &u, &v, &we);
        addedge(u, v, we, 0, 1);
        addedge(u, v, 1.0/(1.0-we), 1, 2);
        addedge(u, v, 1.0-1.0/we, 2, 0);
        addedge(v, u, we, 0, 1);
        addedge(v, u, 1.0/(1.0-we), 1, 2);
        addedge(v, u, 1.0-1.0/we, 2, 0);
    }
    double ans = dij();
    if(ans == DBL_MAX) printf("NO");
    else printf("%.2lf", ans);
    return 0;
}