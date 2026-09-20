#include <iostream>
#include <vector>
#include <tuple>
#include <queue>
#include <algorithm>
#define all(x) x.begin(), x.end()
#define sz(x) (int)x.size()
using namespace std;
template <typename T>
using vec = vector<T>;
using ll = long long;
using pii = pair<int, int>;
using t4i = tuple<int, int, int, int>;
const int INF = 0x3f3f3f3f;

struct Solution
{
    int n, N, m, s, t;
    vec<vec<int>> e;
    vec<pii> edges;
    void solve(void)
    {
        N = n + 1;
        e.assign(N, {});
        edges.assign(2 * m, {});

        for (int i = 0; i < 2 * m; i += 2)
        {
            int u, v, w;
            cin >> u >> v >> w;
            edges[i] = {v, w};
            edges[i ^ 1] = {u, 0};
            e[u].push_back(i);
            e[v].push_back(i ^ 1);
        }

        cout << dinic() << '\n';
    }

    vec<int> dep;
    bool bfs(void)
    {
        dep.assign(N, INF);
        queue<int> q;
        q.push(s);
        dep[s] = 0;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (int i = 0; i < sz(e[u]); ++i)
            {
                auto [v, cap] = edges[e[u][i]];
                if (!cap || dep[v] != INF) continue;
                dep[v] = dep[u] + 1;
                q.push(v);
            }
        }
        // for (int i = 1; i <= n; ++i)
        //     cout << i << ':' << dep[i] << '\n';
        return dep[t] != INF;
    }

    vec<int> cur;
    ll dfs(void)
    {
        cur.assign(N, 0);
        return dfs(s, INF);
    }
    ll dfs(int u, ll flow)
    {
        if (u == t || flow == 0) return flow;
        ll res = 0;
        for (int &i = cur[u]; i < sz(e[u]); ++i)
        {
            int idx = e[u][i];
            auto &[v, cap] = edges[idx];
            if (dep[v] != dep[u] + 1) continue;
            ll d = dfs(v, min(flow - res, (ll)cap));
            res += d, cap -= d;
            edges[idx ^ 1].second += d;
        }
        return res;
    }

    ll dinic(void)
    {
        ll ans = 0;
        while (bfs()) ans += dfs();
        return ans;
    }

    Solution(int n_, int m_, int s_, int t_)
        : n(n_), N(n + 1), m(m_), s(s_), t(t_) {}
};

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T = 1;
    // cin >> T;
    while (T--)
    {
        int n, m, s, t;
        cin >> n >> m >> s >> t;
        Solution sol(n, m, s, t);
        sol.solve();
    }
}