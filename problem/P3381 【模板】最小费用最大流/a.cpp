#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <tuple>
#define sz(x) (int)x.size()
using namespace std;
using ll = long long;
template<typename T>
using Vec = vector<T>;
using t4i = tuple<int, int, int, int>;
const int INF = 0x3f3f3f3f;

struct Edge {int v, c, w;};

struct Solution
{
    int n, m, s, t, N, ans1, ans2;
    Vec<Vec<int>> e;
    Vec<Edge> es;
    Vec<t4i> pes;

    void run(void)
    {
        cin >> n >> m >> s >> t;
        N = n + 1, ans1 = ans2 = 0;
        e.assign(N, {});
        es.assign(2 * m, {});
        pes.assign(m, {});
        for (auto &[u, v, c, w] : pes)
            cin >> u >> v >> c >> w;
        
        for (int i = 0; i < m; ++i)
        {
            auto [u, v, c, w] = pes[i];
            int l = i << 1, r = (i << 1) | 1;
            es[l] = {v, c, w}, es[r] = {u, 0, -w};
            e[u].push_back(l), e[v].push_back(r);
        }

        dinic();
    }

    Vec<int> cur;
    int dfs(void)
    {
        cur.assign(N, 0);
        vis.assign(N, false);
        return dfs(s, INF);
    }
    int dfs(int u, int flow)
    {
        if (u == t) return flow;
        int res = 0;
        vis[u] = true;
        for (int &i = cur[u]; i < sz(e[u]); ++i)
        {
            auto &[v, c, w] = es[e[u][i]];
            int w_ =  h[u] + w - h[v];
            if (!c || vis[v] || d[u] + w_ != d[v]) continue;
            int f = dfs(v, min(c, flow));
            c -= f, es[e[u][i] ^ 1].c += f;
            res += f, flow -= f, ans2 += w * f;
            if (!flow) break;
        }
        vis[u] = false;
        return res;
    }

    void dinic(void)
    {
        bellman_ford();
        // spfa();
        h = d;

        while (dijkstra())
        {
            ans1 += dfs();
            for (int i = 1; i <= n; ++i) h[i] += d[i];
        }

        cout << ans1 << ' ' << ans2 << '\n';
    }

    Vec<int> d, h;
    void bellman_ford(void)
    {
        d.assign(N, INF);
        d[s] = 0;
        for (int i = 1; i <= n - 1; ++i)
            for (auto [u, v, c, w] : pes)
                if (c) d[v] = min(d[v], d[u] + w);
    }

    void spfa(void)
    {
        d.assign(N, INF);
        queue<int> q;
        d[s] = 0;
        q.push(s);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (int i : e[u])
            {
                auto [v, c, w] = es[i];
                if (c && d[u] + w < d[v])
                {
                    d[v] = d[u] + w;
                    q.push(v);
                }
            }
        }
    }
    
    Vec<bool> vis;
    bool dijkstra(void)
    {
        d.assign(N, INF);
        vis.assign(N, false);
        using pii = pair<int, int>;
        priority_queue<pii, Vec<pii>, greater<>> q;
        q.push({0, s});
        d[s] = 0;
        while (!q.empty())
        {
            auto [_, u] = q.top();
            q.pop();
            if (vis[u]) continue;
            vis[u] = 1;
            for (int i : e[u])
            {
                auto [v, c, w] = es[i];
                int w_ = h[u] + w - h[v];
                if (c && d[u] + w_ < d[v])
                {
                    d[v] = d[u] + w_;
                    q.push({d[v], v});
                }
            }
        }
        return d[t] != INF;
    }
} s;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T = 1;
    // cin >> T;
    while (T--)
        s.run();
}