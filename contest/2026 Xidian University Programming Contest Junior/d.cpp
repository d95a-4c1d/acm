#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

template <typename T>
using V = std::vector<T>;

template <typename T1, typename T2>
using P = std::pair<T1, T2>;

struct Edge
{
    int u, v, id;
};

using ll = long long;

struct DSU
{
    V<int> fa, siz;
    DSU(int n) : fa(n + 1), siz(n + 1, 1)
    {
        std::iota(fa.begin(), fa.end(), 0);
    }

    int root(int x)
    {
        return fa[x] == x ? x : (fa[x] = root(fa[x]));
    }

    int size(int x)
    {
        return siz[root(x)];
    }

    bool same(int x, int y)
    {
        return root(x) == root(y);
    }

    void merge(int u, int v)
    {
        u = root(u), v = root(v);
        fa[v] = u;
        siz[u] += siz[v];
    }
};

ll process(int n, const V<Edge> &origin, const V<Edge> &real)
{
    V<bool> weak(n);
    DSU dsu(n);
    ll ans = 0;
    for (int i = n - 1; i >= 1; --i)
    {
        auto [ou, ov, oid] = origin[i];
        if (!dsu.same(ou, ov) && weak[oid])
            dsu.merge(ou, ov);
        weak[oid] = true;

        auto [ru, rv, rid] = real[i];
        if (!dsu.same(ru, rv) && weak[rid])
        {
            ans += (ll)dsu.size(ru) * dsu.size(rv);
            dsu.merge(ru, rv);
        }
        weak[rid] = true;
    }
    return ans;
}

void solve(void)
{
    using std::cin, std::cout;
    int n;
    cin >> n;
    V<P<int, Edge>> es(n);
    for (int i = 1; i <= n - 1; ++i)
    {
        auto &[ai, edge] = es[i];
        auto &[u, v, id] = edge;
        id = i, cin >> u >> v >> ai;
    }
    V<Edge> origin(n), real(n);
    for (int i = 1; i <= n - 1; ++i)
        origin[i] = es[i].second;
    std::sort(es.begin(), es.end(), [](auto a, auto b) {
        return a.first < b.first;
    });
    for (int i = 1; i <= n - 1; ++i)
        real[i] = es[i].second;
    
    ll ans = process(n, origin, real);
    cout << ans << '\n';
}

int main(void)
{
    std::cin.tie(nullptr)->sync_with_stdio(false);
    solve();
}