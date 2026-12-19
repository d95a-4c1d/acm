#include <cstdio>
#include <vector>
#include <algorithm>
#include <functional>
#include <numeric>
using namespace std;
typedef unsigned long long ull;

vector<ull> v;
void ins(ull x)
{
    for (ull &i : v) x = min(x, x ^ i);
    for (ull &i : v) i = min(i, i ^ x);
    if (x) v.push_back(x);
}
ull qmax(ull x)
{
    for (ull &i : v) x = max(x, x ^ i);
    return x;
}

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);

    vector<vector<pair<int,ull>>> e(n + 1);
    while (m--)
    {
        int u, v;
        ull w;
        scanf("%d%d%llu", &u, &v, &w);
        e[u].push_back({v, w});
        e[v].push_back({u, w});
    }

    ull ans = 0ull;
    vector<bool> vis(n + 1);
    vector<ull> dis(n + 1);
    function<void(int,ull)> f = [&](int u, ull d)
    {
        if (u == n) ans = d;
        vis[u] = true, dis[u] = d;
        for (auto i : e[u])
            if (!vis[i.first]) f(i.first, d ^ i.second);
            else ins(dis[i.first] ^ d ^ i.second);
    }; f(1, 0ull);
    return printf("%llu", qmax(ans)), 0;
}