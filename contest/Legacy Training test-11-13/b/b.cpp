#include <cstdio>
#include <vector>
#include <utility>
#include <algorithm>
#define int long long
using namespace std;

struct edge{int to, dis;};

struct graph
{
    int n;
    vector<vector<edge>> e;
    vector<int> age;
    graph(int _n) : n(_n), e(_n + 1), age(_n + 1) {}
    void add(int u, int v, int w) {e[u].push_back({v, w});}
};

pair<int, int> dfs(const graph &g, int l, int r, int u, int p)
{
    int sz = l <= g.age[u] && g.age[u] <= r;
    int sum = 0;
    for(const auto &i : g.e[u]) if(i.to != p)
    {
        auto pr = dfs(g, l, r, i.to, u);
        sum += pr.first + pr.second * i.dis;
        sz += pr.second;
    }
    return make_pair(sum, sz);
}

signed main(void)
{
    freopen("b.in", "r", stdin);
    freopen("b.out", "w", stdout);
    int n, Q, A;
    scanf("%lld%lld%lld", &n, &Q, &A);
    graph g(n);
    for(int i = 1; i <= n; ++i) scanf("%lld", &g.age[i]);
    for(int i = 2; i <= n; ++i)
    {
        int u, v, w;
        scanf("%lld%lld%lld", &u, &v, &w);
        g.add(u, v, w), g.add(v, u, w);
    }
    int ans = 0;
    while(Q--)
    {
        int u, a, b;
        scanf("%lld%lld%lld", &u, &a, &b);
        int l = min((a + ans) % A, (b + ans) % A);
        int r = max((a + ans) % A, (b + ans) % A);
        printf("%lld\n", dfs(g, l, r, u, 0).first);
    }
    return 0;
}