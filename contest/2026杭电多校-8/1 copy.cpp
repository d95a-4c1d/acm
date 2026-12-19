#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct ufs
{
    vector<int> fa;
    ufs(int size) : fa(size)
    {
        for (int i = 0; i < fa.size(); ++i)
            fa[i] = i;
    }
    int root(int x)  { return fa[x] = fa[x] == x ? x : root(fa[x]); }
    int operator[](int idx) { return root(idx); }
    void merge(int x, int y)
    {
        fa[root(y)] = root(x);
    }
};

struct ColorCalc
{
    int n;
    const vector<bool> &deleted;
    const vector<vector<int>> &e;
    ufs &color;

    ColorCalc(int n,
        const vector<bool> &deleted,
        const vector<vector<int>> &e,
        ufs &color
    ): n(n), deleted(deleted), e(e), color(color) {}

    void dfs(int u)
    {
        if (deleted[u])
            return;
    
        for (int v : e[u])
        {
            if (color[v] == color[u])
                continue;z
            color.fa[v] = u;
            dfs(v);
        }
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

    ufs color(n + 1);
    ColorCalc rc(n, deleted, e, color);
    rc.dfs(1);
    // for (int i = 1; i <= n; ++i)
    // {
    //     rc.dfs(i);
    // }

    if (color[n] == color[1])
        return cout << "YES" << '\n', void();

    for (int i = q - 1; i >= 0; --i)
    {
        deleted[p[i]] = false;
        rc.dfs(p[i]);
        if (color[n] == color[1])
            return cout << i << '\n', void();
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