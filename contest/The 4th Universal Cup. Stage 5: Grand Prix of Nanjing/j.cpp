#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
template <typename T>
using V = vector<T>;
template <typename T1, typename T2>
using P = pair<T1, T2>;

struct Solution
{
    int n, N;
    V<V<int>> e;
    V<P<int, int>> rec;
    void add(int u, int v)
    {
        rec.push_back({u, v});
    }
    void build(int n_)
    {
        n = n_;
        N = n + 1;
        e.assign(N, {});
        for (auto [u, v] : rec)
            e[u].push_back(v), e[v].push_back(u);
        rec.clear();
    }

    int ts, sccid;
    V<int> dfn, low, stk, scc;
    void dfs_scc(int u, int p)
    {
        stk.push_back(u);
        low[u] = dfn[u] = ++ts;
        for (int v : e[u])
        {
            if (v == p)
                continue;

            if (dfn[v])
                low[u] = min(low[u], dfn[v]);
            else
            {
                dfs_scc(v, u);
                low[u] = min(low[u], low[v]);
            }
        }
        if (low[u] >= dfn[u])
        {
            int id = ++sccid;
            while (stk.back() != u)
            {
                scc[stk.back()] = id;
                stk.pop_back();
            }
            scc[u] = id;
            stk.pop_back();
        }
    }
    void dfs_scc(void)
    {
        ts = 0, sccid = 0;
        dfn.assign(N, 0);
        low.assign(N, 0);
        scc.assign(N, 0);
        dfs_scc(1, 0);
        // for (int i = 1; i <= n; ++i)
        //     cout << i << ": " << scc[i] << '\n';
    }

    V<int> ans;
    void dfs_bcc(int u, int p)
    {
        bool isart = false;
        int cnt = 0;
        low[u] = dfn[u] = ++ts;
        for (int v : e[u])
        {
            if (v == p)
                continue;
            if (dfn[v])
                low[u] = min(low[u], dfn[v]);
            else
            {
                dfs_bcc(v, u);
                ++cnt;
                if (low[v] >= dfn[u])
                    isart = true;
                low[u] = min(low[u], low[v]);
            }
        }
        if ((p == 0 && cnt >= 2) || ((p != 0) && isart))
        {
            bool exist = false;
            for (int v : e[u])
                if (scc[v] != scc[u])
                {
                    exist = true;
                    break;
                }
            if (!exist)
                ans.push_back(u);
        }
    }
    void dfs_bcc(void)
    {
        ts = 0;
        dfn.assign(N, 0);
        low.assign(N, 0);
        dfs_bcc(1, 0);
    }
    void run(void)
    {
        dfs_scc();
        dfs_bcc();
        sort(ans.begin(), ans.end());
    }
};

void solve(void)
{
    int n, m;
    cin >> n >> m;
    Solution s;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        s.add(u, v);
    }
    s.build(n);
    s.run();
    if (s.ans.empty())
        return cout << "Empty\n", void();
    for (int it : s.ans)
        cout << it << ' ';
    cout << '\n';
}

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin >> T;
    while (T--)
        solve();
}