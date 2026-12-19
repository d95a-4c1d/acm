#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct ColorCalc
{
    int n;
    const vector<bool> &deleted;
    const vector<vector<int>> &e;
    vector<int> &color;

    ColorCalc(int n, 
        const vector<bool> &deleted,
        const vector<vector<int>> &e,
        vector<int> &color
    ): n(n), deleted(deleted), e(e), color(color) {}

    void dfs(int u)
    {
        if (deleted[u])
            return;
    
        for (int v : e[u])
        {
            if (color[v] == color[u])
                continue;
            color[v] = color[u];
            dfs(v);
        }
    }

    void run(void)
    {
        color[1] = 1;
        dfs(1);
    }

    void update(int u)
    {
        dfs(u);
    }
};

void solve(void)
{
    int n, m, q;
    cin >> n >> m >> q;
    vector<vector<int>> e(n + 1);
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
    }

    vector<int> p(q);
    vector<bool> deleted(n + 1);
    for (int i = 0; i < q; ++i)
    {
        cin >> p[i];
        deleted[p[i]] = true;
    }

    vector<int> color(n + 1);
    ColorCalc rc(n, deleted, e, color);
    rc.run();

    if (color[n] == 1)
    {
        cout << "YES" << '\n';
        return;
    }

    for (int i = q - 1; i >= 0; --i)
    {
        deleted[p[i]] = false;
        if (color[p[i]] == 1)
            rc.dfs(p[i]);
        if (color[n] == 1)
        {
            cout << i << '\n';
            return;
        }
    }

    cout << "NO" << '\n';
}

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
        solve();
}