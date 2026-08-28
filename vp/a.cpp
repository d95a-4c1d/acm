#include <climits>
#include <vector>
#include <bitset>
#include <algorithm>
#include <iostream>
#include <queue>
#include <array>
using namespace std;

const int MAXA = 6e4 + 5;
const int INF = 0x3f3f3f3f;

struct edge{int v, a, b;};

struct re
{
    long long a, b;
    friend bool operator<(const re &lhs, const re &rhs)
    {
        auto [a1, b1] = lhs;
        auto [a2, b2] = rhs;
        if (a1 * b1 != a2 * b2)
            return a1 * b1 < a2 * b2;
        return a1 < a2;
    }
};

class Solution
{
    int n, m;
    vector<array<int, MAXA>> d;
    vector<vector<edge>> e;
    vector<bitset<MAXA>> vis;

public:
    Solution(int n, int m) : n(n), m(m), d(n + 1), e(n + 1), vis(n + 1)
    {
        for (int i = 1, u, v, a, b; i <= m; ++i)
            cin >> u >> v >> a >> b, e[u].push_back(edge{v, a, b});
        auto cmp = [](const edge &lhs, const edge &rhs) {
            return lhs.b > rhs.b;
        };
        priority_queue<edge, vector<edge>, decltype(cmp)> q(cmp);
        q.push(edge{1, 0, 0});
        for (int i = 1; i <= n; ++i)
            d[i].fill(INF);
        while (!q.empty())
        {
            auto [u, a, b] = q.top();
            q.pop();
            if (a >= MAXA || vis[u][a])
                continue;
            vis[u][a] = true;
            d[u][a] = min(d[u][a], b);  

            for (const auto &[v, ea, eb] : e[u])
                q.push(edge{v, a + ea, b + eb});
        }
        re ans{INF, INF};
        if (d[n][0] != INF)
            ans = re{0, 0};
        for (int a = 1; a < MAXA; ++a)
            ans = min(ans, re{a, d[n][a]});
        cout << ans.a << ' ' << ans.b << '\n';
    }
};

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n, m;
        cin >> n >> m;
        Solution (n, m);
    }
}