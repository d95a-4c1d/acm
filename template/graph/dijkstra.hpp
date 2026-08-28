#pragma once
#include <functional>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

using ll = long long;
using Edge = pair<int, int>;

vector<ll> dijkstra(const vector<vector<Edge>> &g, int s)
{
    const ll INF = 0x3f3f3f3f3f3f3f3fLL;
    vector<ll> dis(g.size(), INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> q;
    dis[s] = 0;
    q.emplace(0, s);

    while (!q.empty())
    {
        auto [d, u] = q.top();
        q.pop();
        if (d != dis[u])
            continue;
        for (auto [v, w] : g[u])
            if (dis[v] > d + w)
            {
                dis[v] = d + w;
                q.emplace(dis[v], v);
            }
    }
    return dis;
}
