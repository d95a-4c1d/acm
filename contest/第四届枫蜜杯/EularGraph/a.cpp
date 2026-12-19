#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

struct Graph
{
    static const int n = 500;
    int m;
    V<V<P<int, int>>> e;
    void read(void)
    {
        cin >> m;
        e.assign(n + 1, {});
        for (int i = 1; i <= m; ++i)
        {
            int u, v;
            cin >> u >> v;
            e[u].push_back({v, i});
            e[v].push_back({u, i});

        }
    }

    void sort_edge(void)
    {
        for (int i = 1; i <= n; ++i)
            sort(all(e[i]));
    }

    V<int> hierholzer(void)
    {
        struct DFS : Graph
        {
            V<bool> vis;
            V<int> cur, ans;
            DFS(Graph &g) : Graph(g), vis(m + 1), cur(n + 1) {}
            void dfs(int u)
            {
                for (int &i = cur[u]; i < sz(e[u]);)
                {
                    auto [v, id] = e[u][i++];
                    if (!vis[id])
                        vis[id] = true, dfs(v);
                }
                ans.push_back(u);
            }
        } dfs(*this);
        int s1 = -1, s2 = -1;
        for (int i = 1; i <= n; ++i)
        {
            if (sz(e[i]) % 2 == 1)
            {
                s1 = i;
                break;
            }
        }
        for (int i = 1; i <= n; ++i)
        {
            if (sz(e[i]) > 0)
            {
                s2 = i;
                break;
            }
        }
        if (s1 != -1)
            dfs.dfs(s1);
        else
            dfs.dfs(s2);
        reverse(all(dfs.ans));
        return dfs.ans;
    }
};

void solve(void)
{
    Graph g;
    g.read();
    g.sort_edge();
    auto ans = g.hierholzer();
    for (int it : ans)
        cout << it << '\n';
}

int main(void)
{
    solve();
}