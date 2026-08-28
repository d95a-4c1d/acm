#pragma once
#include <algorithm>
#include <limits>
#include <queue>
#include <vector>
using namespace std;

template <class T>
struct Dinic
{
    struct Edge
    {
        int to, rev;
        T cap;
    };

    vector<vector<Edge>> g;
    vector<int> level, cur;

    explicit Dinic(int n) : g(n), level(n), cur(n) {}

    void add_edge(int u, int v, T cap)
    {
        g[u].push_back({v, (int)g[v].size(), cap});
        g[v].push_back({u, (int)g[u].size() - 1, 0});
    }

    bool bfs(int s, int t)
    {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (const auto &e : g[u])
                if (e.cap > 0 && level[e.to] == -1)
                    level[e.to] = level[u] + 1, q.push(e.to);
        }
        return level[t] != -1;
    }

    T dfs(int u, int t, T flow)
    {
        if (u == t)
            return flow;
        for (int &i = cur[u]; i < (int)g[u].size(); ++i)
        {
            Edge &e = g[u][i];
            if (e.cap <= 0 || level[e.to] != level[u] + 1)
                continue;
            T pushed = dfs(e.to, t, min(flow, e.cap));
            if (pushed > 0)
            {
                e.cap -= pushed;
                g[e.to][e.rev].cap += pushed;
                return pushed;
            }
        }
        return 0;
    }

    T max_flow(int s, int t)
    {
        T ans = 0, inf = numeric_limits<T>::max();
        while (bfs(s, t))
        {
            fill(cur.begin(), cur.end(), 0);
            while (T flow = dfs(s, t, inf))
                ans += flow;
        }
        return ans;
    }
};
