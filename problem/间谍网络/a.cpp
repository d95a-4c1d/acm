#include <assert.h>
#include <cstdio>
#include <vector>
#include <stack>
#include <algorithm>
#include <functional>
#define int long long
#define qmin(x, y) (y < x && (x = y))
using namespace std;

const int INF = 0x3f3f3f3f;

struct graph
{
    int n;
    vector<vector<int>> e;
    graph(int _n) : n(_n), e(n + 1) {}
    virtual void add(int u, int v) {e[u].push_back(v);}
};

struct net : graph
{
    vector<int> cost;
    net(int _n) : graph(_n), cost(_n + 1, INF) {}
};

struct dagnet : net
{
    vector<int> in, minid;
    dagnet(int _n) : net(_n), in(_n + 1), minid(_n + 1, INF) {}
    void add(int u, int v) override
    {
        e[u].push_back(v);
        ++in[v];
    }
};

struct tarjan
{
    const net &g;
    dagnet res;
    int idcnt = 0, tm = 0;
    vector<int> id, dfn, low, stk;
    vector<bool> vis;
    vector<int>::iterator top;
    void dfs(int u)
    {
        dfn[u] = low[u] = ++tm;
        *++top = u, vis[u] = true;
        for(int v : g.e[u])
        {
            if(!dfn[v]) dfs(v), low[u] = min(low[u], low[v]);
            else if(vis[v]) low[u] = min(low[u], dfn[v]);
        }
        if(dfn[u] == low[u] && ++idcnt)
        {
            int x;
            do
            {
                id[x = *top--] = idcnt, vis[x] = false;
                qmin(res.cost[idcnt], g.cost[x]);
                qmin(res.minid[idcnt], x);
            } while(x != u);
        }
    }
    tarjan(const net &_g) :
        g(_g), res(g.n),
        id(g.n + 1), dfn(g.n + 1), low(g.n + 1), stk(g.n + 1),
        vis(g.n + 1), top(stk.begin())
    {
        for(int i = 1; i <= g.n; ++i)
            if(!dfn[i]) dfs(i);
        for(int u = 1; u <= g.n; ++u)
            for(int v : g.e[u])
                if(id[u] != id[v])
                    res.add(id[u], id[v]);
        res.n = idcnt;
    }
};

void sol(const dagnet &g)
{
    int sum = 0;
    for(int i= 1; i <= g.n; ++i)
        if(!g.in[i])
            sum += g.cost[i];

    if(sum >= INF)
    {
        int minn = INF;
        vector<bool> vis(g.n + 1);
        function<void(int)> dfs = [&](int u)
        {
            if(!vis[u]) qmin(minn, g.minid[u]);
            for(int v : g.e[u])
                if(vis[u] && !vis[v])
                    vis[v] = true, dfs(v);
        };
        for(int u = 1; u <= g.n; ++u)
            if(!vis[u])
            {
                if(g.cost[u] < INF) vis[u] = true;
                dfs(u);
            }
        printf("NO\n%lld\n", minn);
    }
    else printf("YES\n%lld\n", sum);
}

signed main(void)
{
    int n;
    scanf("%lld", &n);
    net g(n);
    int p;
    scanf("%lld", &p);
    for(int i = 1; i <= p; ++i)
    {
        int id, cost;
        scanf("%lld%lld", &id, &cost);
        g.cost[id] = cost;
    }
    int r;
    scanf("%lld", &r);
    for(int i = 1; i <= r; ++i)
    {
        int u, v;
        scanf("%lld%lld", &u, &v);
        g.add(u, v);
    }
    sol(tarjan(g).res);
    return 0;
}