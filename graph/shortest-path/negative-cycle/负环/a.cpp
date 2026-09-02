#include <cstdio>
#include <climits>
#include <vector>
#include <queue>
#define qmin(a, b) (b < a && (a = b))
#define int long long
using namespace std;

struct edge
{
    int to, dis;
};

struct graph
{
    int n;
    vector<vector<edge>> e;
    graph(int _n) : n(_n), e(n + 1) {}
    void add(int u, int v, int w)
    {
        e[u].push_back({v, w});
    }
};

bool SPFA(const graph &g)
{
    vector<int> cnt(g.n + 1, 0);
    vector<int> d(g.n + 1, LLONG_MAX);
    vector<bool> vis(g.n + 1);
    queue<int> q;
    q.push(1), d[1] = 0, vis[1] = true;
    while(!q.empty())
    {
        int u = q.front(); q.pop(), vis[u] = false;
        for(const edge &i : g.e[u])
            if(qmin(d[i.to], d[u] + i.dis))
            {
                if(++cnt[i.to] >= g.n) return true;
                if(!vis[i.to]) q.push(i.to);
            }
    }
    return false;
}

signed main(void)
{
    int T;
    scanf("%lld", &T);
    while(T--)
    {
        int n, m;
        scanf("%lld%lld", &n, &m);
        graph g(n);
        while(m--)
        {
            int u, v, w;
            scanf("%lld%lld%lld", &u, &v, &w);
            g.add(u, v, w);
            if(w >= 0) g.add(v, u, w);
        }
        puts(SPFA(g) ? "YES" : "NO");
    }
    return 0;
}