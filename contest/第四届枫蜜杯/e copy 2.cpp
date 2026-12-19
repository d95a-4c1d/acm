#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std;

#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

void answer(const V<int> &ans)
{
    cout << sz(ans) << '\n';
    for (int it : ans)
        cout << it << ' ';
    cout << '\n';
}

struct FmGraph
{
    int n, m, k;
    V<V<P<int, int>>> e;
    V<int> tp;
    void read(void)
    {
        cin >> n >> m >> k;
        e.assign(n + 1, {});
        tp.assign(n + 1, 0);
        for (int i = 1; i <= m; ++i)
        {
            int u, v;
            cin >> u >> v;
            e[u].push_back({v, i});
            e[v].push_back({u, i});
        }
        for (int i = 1; i <= k; ++i)
        {
            int a, b;
            cin >> a >> b;
            tp[a] = b;
            tp[b] = a;
        }
    }

    V<int> hierholzer_impl(void)
    {
        struct DFS : FmGraph
        {
            int ecnt;
            V<bool> vis;
            V<int> cur, ans;
            DFS(FmGraph &g) : FmGraph(g), ecnt(m), vis(m + 1), cur(n + 1) {}
            void dfs(int u, int p)
            {
                // cout << ">>> ";
                // cout << u << '\n';
                if (tp[u] && tp[u] != p)
                    dfs(tp[u], u);
                for (int &i = cur[u]; i < sz(e[u]);)
                {
                    auto [v, id] = e[u][i++];
                    if (!vis[id])
                        --ecnt, vis[id] = true, dfs(v, u);
                }
                ans.push_back(u);
            }
            bool check(void)
            {
                return ecnt == 0;
            }
        } dfs(*this);

        V<int> ss;
        int s;
        for (int i = 1; i <= n; ++i)
        {
            if (!e[i].empty())
                s = i;
            if (tp[i])
            {
                int d = abs(sz(e[i]) - sz(e[tp[i]]));
                if (d > 1)
                    return {};
                if (d == 1 && sz(e[i]) > sz(e[tp[i]]))
                    ss.push_back(i);
            }
            else if (sz(e[i]) % 2 == 1)
                ss.push_back(i);
        }

        if (sz(ss) == 0)
            dfs.dfs(s, tp[s]);
        if (sz(ss) == 2)
            dfs.dfs(ss[0], tp[ss[0]]);
        return dfs.check() ? dfs.ans : V<int>();
    }

    void clean(V<int> &ans)
    {
        if (ans.empty())
            return;

        reverse(all(ans));
        int cnt = 0;
        bool flag = false;
        V<int> res;
        res.reserve(sz(ans));
        res.push_back(ans[0]);
        for (int i = 1; i < sz(ans); ++i)
        {
            if (!flag && tp[ans[i]] == ans[i - 1])
            {
                flag = true;
                res.push_back(ans[i]);
                continue;
            }
            res.push_back(ans[i]);
            flag = false;
            if (++cnt == m)
                break;
        }
        ans.swap(res);
    }
    V<int> hierholzer(void)
    {
        auto ans = hierholzer_impl();
        // answer(ans);
        clean(ans);
        return ans;
    }
};

void solve(void)
{
    FmGraph fmg;
    fmg.read();
    auto ans = fmg.hierholzer();
    if (ans.empty())
        return cout << -1 << '\n', void();
    answer(ans);
}

int main(void)
{
    int T;
    cin >> T;
    while (T--)
        solve();
}