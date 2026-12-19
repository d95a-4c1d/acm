#include <vector>
#include <algorithm>
#include <iostream>
using namespace std;

struct Graph {const int &n; const vector<vector<int>> &e;};

class DP : Graph
{
    int lim;
    pair<int, int> dfs(int u, int p, int du)
    {
        int sum = 0, dst = (u != 1 && e[u].size() == 1) ? du : 0;
        for (int v : e[u])
            if (v != p)
            {
                auto [c, dv] = dfs(v, u, du + 1);
                if (dv > dst)
                    dst = dv;
                sum += c;
            }
        if (dst >= lim + du)
            ++sum, dst = du - lim - 1;
        return {sum, dst};
    }

public:
    int calc(void)
    {
        return dfs(1, 0, 0).first;
    }

    DP(Graph g, int lim)
        : Graph(g)
        , lim(lim) {}
};

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> e(n + 1);
    for (int i = 2, u, v; i <= n; ++i)
        cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
    Graph g{n, e};
    auto judge = [&g, m](int x)
    {
        DP dp(g, x);
        return dp.calc() <= m;
    };
    
    int l = 0, r = n - 1;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (judge(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l << endl;
}