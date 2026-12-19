#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Solution
{
    const vector<pair<int, int>> edges;

    vector<vector<int>> e;
    int ans;

    int dfs(int u, int p)
    {
        int first = 0, second = 0;
        for (int v : e[u])
        {
            if (v == p)
                continue;

            int d = dfs(v, u);
            if (d > first)
            {
                second = first;
                first = d;  
            }
            else if (d > second)
                second = d;
        }
        int self = e[u].size() + 1;
        int head = max(self, first + (int)e[u].size() - 1);
        int chain = first + second - 1 + (int)e[u].size() - 2;
        ans = max({ans, self, head, chain});
        // printf("u = %d, head = %d, chain = %d, first = %d, second = %d\n",
        //     u, head, chain, first, second);
        return head;
    }

    Solution(int n, const vector<pair<int, int>>& edges)
    : edges(edges)
    , e(n + 1)
    , ans(0)
    {
        for (auto [u, v] : edges)
        {
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1, 0);
    }
};

int main(void)
{
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> edges(m);
    for (auto &[u, v] : edges)
        cin >> u >> v;

    Solution sol(n, edges);
    cout << sol.ans << endl;
    return 0;
}