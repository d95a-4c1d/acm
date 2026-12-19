#include <vector>
#include <cstdio>
#include <queue>
#include <functional>
#include <utility>
using namespace std;
#define int long long

const int INF = 0x3f3f3f3f3f3f3f3f;

struct edge{int v, w;};

typedef vector<vector<edge>> eet;

struct Dijkstra
{
    const eet &e;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
    
    int calc(int s, int t, int m) // m: 允许的最大魔力波动
    {
        vector<int> dis(e.size(), INF);
        q.push({0, s});
        while (!q.empty())
        {
            auto [d, u] = q.top();
            q.pop();
            if (dis[u] != INF)
                continue;
            dis[u] = d;
            for (auto [v, w] : e[u])
                if (dis[v] == INF && w <= m)
                    q.push({d + w, v});
        }
        return dis[t];
    }

    Dijkstra(const eet &e) : e(e) {}
};

signed main(void)
{
    int n, m, s, t, v;
    scanf("%lld%lld%lld%lld%lld", &n, &m, &s, &t, &v);
    eet e(n + 1);
    for (int i = 0, u, v, w; i < m; ++i)
        scanf("%lld%lld%lld", &u, &v, &w),
        e[u].push_back({v, w}),
        e[v].push_back({u, w});
    
    Dijkstra dij(e);

    auto judge = [&dij, s, t, v](int m){return dij.calc(s, t, m) <= v;};

    int l = 0, r = 1 << 30;
    while (l < r)
    {
        int m = (l + r) / 2;
        if (judge(m))
            r = m;
        else
            l = m + 1;
    }
    if (r == 1 << 30)
        printf("%lld\n", dij.calc(s, t, INF));
    else
        printf("%lld\n", l);
    return 0;
}