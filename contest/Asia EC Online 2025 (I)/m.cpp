#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const long long INF = 0x3f3f3f3f3f3f3f3f;

struct Solution
{
    struct Edge
    {
        int v, w;
    };

    int n;
    vector<long long> d, prev;
    vector<vector<Edge>> e;
    vector<pair<int, int>> tlp;

    Solution(int n_, int m_)
        : n(n_), d(n_ + 1, INF), e(n_ + 1), tlp(m_) {}

    void read(void)
    {
        for (int i = 1; i <= n - 1; ++i)
        {
            int u, v, w;
            cin >> u >> v >> w;
            e[u].emplace_back(v, w);
            e[v].emplace_back(u, w);
        }

        for (auto &[u, v] : tlp)
            cin >> u >> v;
    }

    void dfs_up(int u, int p)
    {
        for (auto [v, w] : e[u])
        {
            if (v != p)
            {
                dfs_up(v, u);
                d[u] = min(d[u], d[v] + w);
            }
        }
    }

    void dfs_down(int u, int p)
    {
        for (auto [v, w] : e[u])
        {
            if (v != p)
            {
                d[v] = min(d[v], d[u] + w);
                dfs_down(v, u);
            }
        }
    }

    void road_relax(void)
    {
        dfs_up(1, 0);
        dfs_down(1, 0);
    }

    void bellman(void)
    {
        prev = d;
        for (auto [u, v] : tlp)
        {
            d[v] = min(d[v], prev[u]);
            d[u] = min(d[u], prev[v]);
        }
    }

    void answer(void)
    {
        long long ans = 0;
        for (int i = 1; i <= n; ++i)
            ans += d[i];
        cout << ans << '\n';
    }

    void run(void)
    {
        read();
        d[1] = 0;
        road_relax();
        answer();
        for (int k = 1; k <= n; ++k)
            bellman(), road_relax(), answer();
    }
};

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T = 1;
    // cin >> T;
    while (T--)
    {
        int n, m;
        cin >> n >> m;
        Solution sol(n, m);
        sol.run();
    }
}
