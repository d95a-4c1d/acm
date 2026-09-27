#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;
template <typename T>
using V = vector<T>;
template <typename T1, typename T2>
using P = pair<T1, T2>;

struct Tarjan
{
    V<P<int, int>> rec;
    void add(int u, int v)
    {
        rec.push_back({u, v});
    }

    int n, N;
    V<V<int>> e;
    void build(int pn)
    {
        n = pn, N = n + 1;
        e.assign(N, {});
        for (auto [u, v] : rec)
        {
            e[u].push_back(v);
            e[v].push_back(u);
        }
        rec.clear();
    }

    int ts;
    V<int> dfn, low, ans;
    void dfs(void)
    {
        ts = 0;
        dfn.assign(N, 0);
        low.assign(N, 0);
        ans.clear();
        for (int u = 1; u <= n; ++u)
            if (!dfn[u])
                dfs(u, 0);
        sort(ans.begin(), ans.end());
    }
    void dfs(int u, int p)
    {
        low[u] = dfn[u] = ++ts;
        bool flag = false;
        int cnt = 0;
        for (int v : e[u])
        {
            if (v == p)
                continue;

            if (dfn[v])
                low[u] = min(low[u], dfn[v]);
            else
            {
                ++cnt;
                dfs(v, u);
                low[u] = min(low[u], low[v]);
                if (p != 0 && low[v] >= dfn[u])
                    flag = true;
            }
        }

        if (p == 0 && cnt >= 2)
            flag = true;
        if (flag)
            ans.push_back(u);
    }

    V<int> run(void)
    {
        dfs();
        return ans;
    }
};

int main(void)
{
    int n, m;
    cin >> n >> m;
    Tarjan tarjan;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        tarjan.add(u, v);
    }
    tarjan.build(n);
    auto ans = tarjan.run();
    cout << ans.size() << '\n';
    for (int it : ans)
        cout << it << ' ';
}