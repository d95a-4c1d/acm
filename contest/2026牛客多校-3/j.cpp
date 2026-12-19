#include <iostream>
#include <vector>
#include <queue>
#include <set>
#include <utility>
#include <algorithm>
using namespace std;

const int MAXN = 5e5 + 5;
vector<int> anc[MAXN], son[MAXN], bro[MAXN];
vector<int> e[MAXN];
int du[MAXN], f[MAXN], dep[MAXN], new_fa[MAXN];

void calc_dep(int u, int p, int d)
{
    dep[u] = d;
    for (int v : e[u])
        if (v != p)
            calc_dep(v, u, d + 1);
}

int main(void)
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        e[i].push_back(p);
        e[p].push_back(i);
    }

    calc_dep(1, 0, 0);

    for (int i = 1; i <= n; ++i)
        bro[dep[i]].push_back(i);

    set<pair<int, int>> multi_edge;

    // DAG上加边
    auto link = [&](int u, int v) -> void
    {
        #if 0
        {
            cout << u << ' ' << v << ' ' << multi_edge.count(make_pair(u, v)) << '\n';
        }
        #endif

        if (multi_edge.count(make_pair(u, v)))
            return;
        multi_edge.insert(make_pair(u, v));
        son[v].push_back(u);
        anc[u].push_back(v);
        ++du[u];
    };

    for (int i = 1; i <= q; ++i)
    {
        int u, v;
        cin >> u >> v;
        link(u, v);
    }

    for (int u = 2; u <= n; ++u)
    {
        link(u, 1);
    }

    for (int depth = n; depth >= 1; --depth)
    {
        for (int i : bro[depth])
        {
            sort(anc[i].begin(), anc[i].end(), [](int a, int b) {
                return dep[a] < dep[b];
            });
            for (int j = 1; j < anc[i].size(); ++j)
            {
                int u = anc[i][j], v = anc[i][j - 1];
                link(u, v);
            }
        }
    }

    #if 0
    {
        for (int i = 1; i <= n; ++i)
        {
            cout << i << ':';
            for (int p : anc[i])
                cout << ' ' << p;
            cout << '\n';
        }
    }
    #endif

    #if 1
    queue<int> que;
    que.push(1);
    while (!que.empty())
    {
        int u = que.front();
        que.pop();

        for (int p : anc[u])
            f[u] = max(f[u], f[p] + 1);

        #if 0
        {
            int maxp = -1;
            for (int p : anc[u])
                if (f[p] + 1 == f[u])
                {
                    maxp = p;
                    break;
                }
            if (u != 1)
                cout << maxp << ' ' << u << '\n';
        }
        #endif

        for (int v : son[u])
            if (--du[v] == 0)
                que.push(v);
    }
    #endif

    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += f[i];
    cout << ans;
}