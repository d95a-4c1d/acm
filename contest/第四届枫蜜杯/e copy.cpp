#include <iostream>
#include <vector>
using namespace std;

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

#define sz(x) (int)x.size()

struct FmGraph
{
    int n, m, k;
    V<V<P<int, int>>> adj;
    V<bool> vis;
    void input(void)
    {
        cin >> n >> m >> k;
        adj.assign(n + 1, {});
        vis.assign(m + 1, false);
        for (int i = 1; i <= m; ++i)
        {
            int u, v;
            cin >> u >> v;
            adj[u].push_back({v, i});
            adj[v].push_back({u, i});
        }
        int cnt = 0;
        for (int i = 1; i <= k; ++i)
        {
            int a, b;
            cin >> a >> b;
            int times = min(sz(adj[a]), sz(adj[b]));
            V<int> tmpa, tmpb;
            for (int j = 1; j <= times; ++j)
            {
                ++cnt;
                tmpa.push_back({b, m + cnt});
                tmpb.push_back({a, m + cnt});
                vis.push_back(false);
            }
            ;
        }
    }

    V<int> stk;
    void dfs(void)
    {
        stk.reserve(n + 1);
        for (int i = 1; i <= n; ++i)
        {
            if (sz(adj[i]) % 2 == 1)
            {
                dfs(i, 0);
                return;
            }
        }
        dfs(1, 0);
    }

    void dfs(int u, int p)
    {
        bool flag = false;
        for (auto [v, id] : adj[u])
        {
            if (!vis[id])
            {
                vis[id] = true;
                flag = true;
                dfs(v, u);
            }
        }
        stk.push_back(u);
    }

    void output(void)
    {
        for (int id = 1; id <= m; ++id)
        {
            if (!vis[id])
            {
                cout << -1 << '\n';
                return;
            }
        }
        cout << sz(stk) << '\n';
        for (int i = 0; i < stk.size(); ++i)
            cout << stk[i] << ' ';
        cout << '\n';
    }
};

void solve(void)
{
    FmGraph fmg;
    fmg.input();
    fmg.dfs();
    fmg.output();
}

int main(void)
{
    int T;
    cin >> T;
    while (T--)
        solve();
}