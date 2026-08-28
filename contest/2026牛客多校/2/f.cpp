#include <iostream>
#include <vector>
#include <tuple>
#define int long long
using namespace std;

const int MAXN = 3e5 + 5;

int fa[MAXN], g[MAXN];
vector<int> e[MAXN];

struct Solution
{
    int n;

    void make_root(int u, int p)
    {
        fa[u] = p;
        for (int v : e[u])
            if (v != p)
                make_root(v, u);
    }

    void dfs(int u, int p)
    {
        ;
    }

    void solve(void)
    {
        vector<tuple<int, int, int>> raw(n - 1);
        for (auto &[u, v, w] : raw)
        {
            cin >> u >> v >> w;
            e[u].push_back(v);
            e[v].push_back(u);
        }

        make_root(1, 0);

        for (const auto &[u, v, w] : raw)
        {
            g[fa[v] == u ? v : u] = w;
        }

        dfs(1, 0);
    }

    Solution(int n) : n(n) {}
};