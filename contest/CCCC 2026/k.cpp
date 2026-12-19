#include <cassert>
#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

class Solution
{
    int n;
    const vector<int> &fa;
    const vector<pair<int, int>> &qs;

    vector<int> dep, hd;
    vector<vector<int>> son;

    void dfs1(int u)
    {
        dep[u] = u == 1 ? 0 : dep[fa[u]] + 1;
        for (int v : son[u])
            dfs1(v);
    }

    int head(int u)
    {
        return hd[u] == u ? u : hd[u] = head(hd[u]);
    }

public:
    long long answer(void)
    {
        long long ans = 0;
        for (int col = 1; col <= qs.size(); ++col)
        {
            auto [u, v] = qs[col - 1];
            u = head(u), v = head(v);
            while (u != v)
            {
                if (dep[u] < dep[v])
                    swap(u, v);
                ans += col;
                hd[u] = fa[u];
                u = head(u);
            }
        }
        return ans;
    }

    Solution(int n, const vector<int> &fa, const vector<pair<int, int>> qs)
    : n(n), fa(fa), qs(qs)
    , dep(n + 1)
    , hd(n + 1)
    , son(n + 1)
    {
        for (int i = 2; i <= n; ++i)
            son[fa[i]].push_back(i);
        for (int i = 1; i <= n; ++i)
            hd[i] = i;
        dfs1(1);
    }
};

int main(void)
{
    int n, m;
    cin >> n >> m;
    vector<int> fa(n + 1);
    // fa[1] = 1;
    for (int i = 2; i <= n; ++i)
        cin >> fa[i];
    vector<pair<int, int>> qs(m);
    cin >> qs[0].first >> qs[0].second;
    for (int i = 1; i < qs.size(); ++i)
    {
        auto &[_u, _v] = qs[i];
        auto [u, v] = qs[i - 1];
        _u = (1ll * 114514 * u + 1ll * 1919810 * v) % n + 1;
        _v = (1ll * 415411 * u + 1ll * 8101919 * v) % n + 1;
    }
    cout << Solution(n, fa, qs).answer();
}