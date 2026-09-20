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