#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;
template <typename T>
using V = vector<T>;
template <typename T1, typename T2>
using P = pair<T1, T2>;
using ll = long long;
#define sz(x) (int)x.size()
#define ls(x) (((x) << 1) | 0)
#define rs(x) (((x) << 1) | 1)
const int INF = 0x3f3f3f3f;

struct Dinic
{
    struct E
    {
        int v, c, w;
    };
    
    vector<tuple<int, int, int, int>> rec;
    void add(int u, int v, int c, int w)
    {
        rec.emplace_back(u, v, c, w);
    }

    int n, N;
    V<V<int>> e;
    V<E> es;
    void build(int n_)
    {
        n = n_, N = n + 1;
        e.assign(N, {});
        es.resize(sz(rec) * 2);
        for (int i = 0; i < sz(rec); ++i)
        {
            auto [u, v, c, w] = rec[i];
            es[ls(i)] = {v, c, w}, e[u].push_back(ls(i));
            es[rs(i)] = {u, 0, -w}, e[v].push_back(rs(i));
        }
        rec.clear();
    }

    int s, t;
    P<int, int> run(int s_, int t_)
    {
        s = s_, t = t_;
        int ans1 = 0, ans2 = 0;
        while (spfa())
        {
            auto [res1, res2] = dfs();
            ans1 += res1, ans2 += res2;
        }
        return {ans1, ans2};
    }

    V<int> dis;
    bool spfa(void)
    {
        queue<int> q;
        dis.assign(N, INF);
        q.push(s), dis[s] = 0;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (int id : e[u])
            {
                auto [v, c, w] = es[id];
                if (c && dis[u] + w < dis[v])
                    dis[v] = dis[u] + w, q.push(v);
            }
        }
        // for (int i = 0; i < sz(es); ++i)
        //     cout << es[i].c << ' ';
        // cout << '\n';
        return dis[t] != INF;
    }

    V<int> cur;
    V<bool> vis;
    P<int, int> dfs(void)
    {
        cur.assign(N, 0);
        vis.assign(N, false);
        return dfs(s, INF);
    }
    P<int, int> dfs(int u, int budget)
    {
        int rf = 0, rw = 0;
        vis[u] = true;
        if (u == t || !budget)
            return {budget, 0};
        for (int &i = cur[u]; i < sz(e[u]); ++i)
        {
            int id = e[u][i];
            auto &[v, c, w] = es[id];
            if (c && !vis[v] && dis[u] + w == dis[v])
            {
                auto [df, dw] = dfs(v, min(budget, c));
                rf += df, c -= df, rw += dw + w * df;
                es[id ^ 1].c += df;
                if ((budget -= df) <= 0)
                    break;
            }
        }
        vis[u] = false;
        return {rf, rw};
    }
};

int main(void)
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    Dinic dinic;
    for (int i = 0; i < m; ++i)
    {
        int u, v, c, w;
        cin >> u >> v >> c >> w;
        dinic.add(u, v, c, w);
    }
    dinic.build(n);
    auto [ans1, ans2] = dinic.run(s, t);
    cout << ans1 << ' ' << ans2 << '\n';
}