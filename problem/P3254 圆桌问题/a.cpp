#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <tuple>
using namespace std;
template <typename T> using V = vector<T>;
template <typename... Ts> using T = tuple<Ts...>;
template <typename T1, typename T2> using P = pair<T1, T2>;
using E = P<int, int>;
#define sz(x) (int)x.size()
#define ls(x) (((x) << 1) | 0)
#define rs(x) (((x) << 1) | 1)
#define all(x) x.begin(), x.end()

const int INF = 0x3f3f3f3f;

struct Dinic
{
    V<T<int, int, int>> rec;
    void add(int u, int v, int c) { rec.emplace_back(u, v, c); }

    int n, N;
    V<V<int>> e;
    V<E> es;
    void build(int pn)
    {
        n = pn, N = pn + 1;
        e.assign(N, {});
        es.resize(sz(rec) * 2);
        for (int i = 0; i < sz(rec); ++i)
        {
            auto [u, v, c] = rec[i];
            es[ls(i)] = {v, c};
            es[rs(i)] = {u, 0};
            e[u].push_back(ls(i));
            e[v].push_back(rs(i));
        }
        rec.clear();
    }

    int s, t;
    int run(int ps, int pt)
    {
        s = ps, t = pt;
        int ans = 0;
        while (bfs())
            ans += dfs();
        return ans;
    }

    V<int> dis;
    bool bfs(void)
    {
        dis.assign(N, INF);
        dis[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (int id : e[u])
            {
                auto [v, c] = es[id];
                if (c && dis[v] == INF)
                    dis[v] = dis[u] + 1, q.push(v);
            }
        }
    }

    V<int> cur;
    V<bool> vis;
    int dfs(void)
    {
        cur.assign(N, 0);
        vis.assign(N, false);
        return dfs(s, INF);
    }
    int dfs(int u, int budget)
    {
        if (u == t || !budget)
            return budget;
        vis[u] = 1;
        int res = 0;
        for (int i = cur[u]; i < sz(e[u]); ++i)
        {
            auto &[v, c] = es[e[u][i]];
            if (!vis[v] && c && dis[v] == dis[u] + 1)
            {
                int df = dfs(v, min(budget, c));
                c -= df, res += df;
                es[e[u][i] ^ 1].second += df;
                if (!(budget -= df))
                    break;
            }
        }
        return res;
    }
};

struct Solution
{
    ;
};