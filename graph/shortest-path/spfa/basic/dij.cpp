#include <cstdio>
#include <vector>
#include <queue>
#include <utility>
using namespace std;

#define qmin(a, b) (b < a && (a = b))

struct edge{int to, dis;};

struct graph
{
    int n;
    vector<vector<edge>> e;
    graph(int _n) : n(_n), e(n + 1) {}
    void add(int u, int v, int w)
    {
        e[u].push_back(edge{v, w});
    }
};

vector<int> dij(const graph &g, int s)
{
    vector<int> d(g.n + 1, 2147483647);
    vector<bool> vis(g.n + 1);
    priority_queue<pair<int, int>> q;
    d[s] = 0, q.push({0, s});
    while(!q.empty())
    {
        int u = q.top().second;q.pop();
        if(vis[u]) continue;
        vis[u] = true;
        for(const edge &i : g.e[u])
            if(qmin(d[i.to], d[u] + i.dis))
                q.push({-d[i.to], i.to});
    }
    return vector<int>(d.begin() + 1, d.end());
}

int main(void)
{
    int n, m, s;
    scanf("%d%d%d", &n, &m, &s);
    graph g(n);
    while(m--)
    {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        g.add(u, v, w);
    }
    for(int i : dij(g, s)) printf("%d ", i);
    return 0;
}