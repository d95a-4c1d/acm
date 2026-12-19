#include <vector>
#include <algorithm>
#include <iostream>
using namespace std;

struct Graph {int n; vector<vector<int>> e;};

class DP : Graph
{
    int lim;
    pair<int, int> dfs(int u, int p, int du)
    {
        if (e[u].size() == 1)
            return {0, du};
        
        int sum = 0, dst = 0;
        for (auto v : e[u])
            if (v != p)
            {
                auto [c, dv] = dfs(v, u, du + 1);
                if (dv > dst)
                    dst = dv;
                sum += c;
            }
        if (dst - du > lim)
            ++sum, dst = du - lim - 1;
        return {sum, dst};
    }

public:
    int calc(void)
    {
        auto [sum, dst] = dfs(1, 0, 0);
        return sum + dst > 0;
    }

    DP(Graph g, int lim)
        : Graph(g)
        , lim(lim) {}
};

int main(void)
{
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