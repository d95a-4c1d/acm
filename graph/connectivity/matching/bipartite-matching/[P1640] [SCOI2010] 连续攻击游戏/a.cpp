#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

#define sz(x) (int)x.size()
const int MAXM = 10000;
const int MAXN = 1e6 + 5;

struct Solution
{
    int n, N, ts;
    vector<int> vis, p;
    vector<vector<int>> e;

    Solution()
    {
        const int SIZE = MAXN + MAXM;
        vis.reserve(SIZE);
        p.reserve(SIZE);
        e.reserve(SIZE);
    }

    bool dfs(int u)
    {
        for (int v : e[u])
        {
            if (vis[v] != ts)
            {
                vis[v] = ts;
                if (!p[v] || dfs(p[v]))
                    return p[v] = u, true;
            }
        }
        return false;
    }

    void solve(void)
    {
        cin >> n;
        N = n + MAXM + 1;

        vis.assign(N, 0);
        p.assign(N, 0);
        e.assign(N, {});

        for (int i = 1; i <= n; ++i)
        {
            int a, b;
            cin >> a >> b;
            e[i].push_back(a + n);
            e[i].push_back(b + n);
            e[a + n].push_back(i);
            e[b + n].push_back(i);
        }

        int ans = 0;
        for (ts = 1; ts <= MAXM; ++ts)
            if (dfs(n + ts))
                ans = ts;
            else
                break;
        cout << ans << '\n';
    }
};

int main(void)
{
    int T = 1;
    cin >> T;
    Solution s;
    while (T--)
        s.solve();
}
// Maximum-weight bipartite matching (DFS-style Hungarian algorithm).
struct WeightedSolution
{
    int n, N, ts;
    vector<int> vis, visy, p;
    vector<vector<pair<int, long long>>> e;
    vector<long long> lx, ly, slack;

    bool dfs(int u)
    {
        vis[u] = ts;

        for (auto [v, weight] : e[u])
        {
            if (visy[v] == ts)
                continue;

            long long delta = lx[u] + ly[v] - weight;
            if (delta == 0)
            {
                visy[v] = ts;
                if (!p[v] || dfs(p[v]))
                    return p[v] = u, true;
            }
            else
            {
                slack[v] = min(slack[v], delta);
            }
        }
        return false;
    }

    // Returns the maximum weight of a matching saturating every left vertex.
    long long solve()
    {
        lx.assign(n + 1, -(1LL << 60));
        ly.assign(N + 1, 0);
        p.assign(N + 1, 0);
        vis.assign(n + 1, 0);
        visy.assign(N + 1, 0);
        ts = 0;

        for (int u = 1; u <= n; ++u)
            for (auto [v, weight] : e[u])
                lx[u] = max(lx[u], weight);

        for (int u = 1; u <= n; ++u)
        {
            ++ts;
            slack.assign(N + 1, 1LL << 60);
 
            while (true)
            {
                if (dfs(u))
                    break;

                long long delta = 1LL << 60;
                for (int v = 1; v <= N; ++v)
                    if (visy[v] != ts)
                        delta = min(delta, slack[v]);

                for (int x = 1; x <= n; ++x)
                    if (vis[x] == ts)
                        lx[x] -= delta;

                for (int v = 1; v <= N; ++v)
                {
                    if (visy[v] == ts)
                        ly[v] += delta;
                    else
                        slack[v] -= delta;
                }

                // The next DFS uses the updated equality graph but the same
                // alternating-tree marks must be cleared first.
                fill(vis.begin(), vis.end(), 0);
                fill(visy.begin(), visy.end(), 0);
                ++ts;
            }
        }

        long long ans = 0;
        for (int v = 1; v <= N; ++v)
            if (p[v])
                for (auto [to, weight] : e[p[v]])
                    if (to == v)
                    {
                        ans += weight;
                        break;
                    }
        return ans;
    }
};
