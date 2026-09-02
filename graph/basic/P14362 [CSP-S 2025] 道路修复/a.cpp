#include <climits>
#include <vector>
#include <utility>
#include <tuple>
#include <algorithm>
#include <iostream>
using namespace std;

struct MSU
{
    vector<int> fa;

    int root(int x)
    {
        return fa[x] == x ? x : fa[x] = root(fa[x]);
    }

    bool same(int x, int y)
    {
        return root(x) == root(y);
    }

    void merge(int x, int y)
    {
        fa[root(x)] = root(y);
    }

    MSU(int n) : fa(n + 1)
    {
        for (int i = 1; i <= n; ++i)
            fa[i] = i;
    }
};

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int n, m, k;
    cin >> n >> m >> k;

    vector<tuple<int, int, int>> g(m);
    vector<int> c(k + 1);
    g.reserve(m + n * k);

    for (auto &[w, u, v] : g)
        cin >> u >> v >> w;
    
    // i: V_{n+i}
    for (int i = 1; i <= k; ++i)
    {
        cin >> c[i];
        for (int j = 1; j <= n; ++j)
        {
            int a;
            cin >> a;
            g.push_back({a, n + i, j});
        }
    }

    sort(g.begin(), g.end());

    long long ans = LLONG_MAX;
    for (int s = 0; s < 1 << k; ++s)
    {
        MSU msu(n + k);
        long long sum = 0;
        for (int i = 0; i < k; ++i)
            if ((s >> i) & 1)
                sum += c[i + 1];
        
        int cnt = n + __builtin_popcount(s) - 1;
        for (auto [w, u, v] : g)
        {
            if (!msu.same(u, v) && (u <= n || s >> u - n - 1 & 1))
                msu.merge(u, v), sum += w, --cnt;
            if (!cnt)
                break;
        }
        
        ans = min(ans, sum);
    }

    cout << ans;
}