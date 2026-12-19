#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

template <typename E>
using Adj = V<V<E>>;

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()

struct FmEuler
{
    int n, m;
    const Adj<P<int, int>> &e;
    const V<int> &tp;
    V<bool> vis = V<bool>(m + 1);
    V<int> cur = V<int>(n + 1);

    int deg(int i) { return sz(e[i]); }

    int find_start()
    {
        int diff = 0, start = -1;
        for (int i = 1; i <= n; ++i)
        {
            if (!tp[i] && deg(i) % 2 == 1)
                ++diff, start = i;
            if (tp[i] && deg(i) > deg(tp[i]))
                diff += deg(i) - deg(tp[i]), start = i;
        }
        if (diff == 2)
            return start;
        if (diff != 0)
            return -1;
        for (int i = 1; i <= n; ++i)
            if (deg(i))
                return i;
        return -1;
    }

    V<int> ans;
    void dfs(int u, bool just)
    {
        if (tp[u] && !just)
            dfs(tp[u], true);
        for (int &i = cur[u]; i < sz(e[u]); ++i)
        {
            auto [v, id] = e[u][i];
            if (vis[id])
                continue;
            vis[id] = true;
            dfs(v, false);
        }
        ans.push_back(u);
    }

    V<int> run()
    {
        int start = find_start();
        if (start == -1)
            return V<int>();
        dfs(start, true);
        for (int i = 1; i <= m; ++i)
            if (!vis[i])
                return V<int>();
        reverse(all(ans));
        if (tp[ans.back()])
            ans.pop_back();
        return ans;
    }
};

void solve()
{
    int n, m, k;
    cin >> n >> m >> k;
    Adj<P<int, int>> e(n + 1);
    V<int> tp(n + 1);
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
        tp[a] = b, tp[b] = a;
    }
    FmEuler fme{n, m, e, tp};
    if (auto ans = fme.run(); !ans.empty())
    {
        cout << sz(ans) << '\n';
        for (int it : ans)
            cout << it << ' ';
        cout << '\n';
    }
    else
        cout << "-1" << '\n';
}

int main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
        solve();
}