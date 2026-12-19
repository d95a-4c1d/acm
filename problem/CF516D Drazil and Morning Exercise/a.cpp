#include <iostream>
#include <vector>
#include <deque>
#include <numeric>
#include <algorithm>

using ll = long long;

template <typename T>
using V = std::vector<T>;

template <typename T1, typename T2>
using P = std::pair<T1, T2>;

using std::max, std::cin, std::cout;

const int INF = 0x3f3f3f3f;

struct Dsu
{
    V<int> fa, sz;
    Dsu(int N) : fa(N), sz(N, 1)
    {
        iota(fa.begin(), fa.end(), 0);
    }
    int root(int x)
    {
        return fa[x] = !fa[x] || fa[x] == x ? x : root(fa[x]);
    }
    void merge(int x, int y)
    {
        x = root(x), y = root(y);
        sz[x] += sz[y], fa[y] = x;
    }
};

struct Graph
{
    using T = V<V<P<int, ll>>>;
    const T &e;
    int N() { return e.size(); }
};

struct Farthest : Graph
{
    P<ll, int> dfs(int u, int p)
    {
        P<ll, int> best{0, u};
        for (auto [v, w] : e[u])
        {
            if (v == p)
                continue;
            auto res = dfs(v, u);
            res.first += w;
            best = max(best, res);
        }
        return best;
    }
};

struct FxCalculator : Graph
{
    V<ll> f = V<ll>(N());
    void dfs(int u, int p, ll lenp)
    {
        for (auto [v, w] : e[u])
            if (v != p)
                dfs(v, u, lenp + w);
        f[u] = max(f[u], lenp);
    }
    void dfs(int start)
    {
        dfs(start, 0, 0);
    }
};

struct Process : Graph
{
    V<P<ll, int>> a = V<P<ll, int>>(N());
    V<V<int>> son = V<V<int>>(N());
    void dfs(int u, int p)
    {
        for (auto [v, w] : e[u])
            if (v != p)
                dfs(v, u), son[u].push_back(v);
    }
    Process(const Graph::T &e, const V<ll> &f) : Graph{e}
    {
        for (int i = 1; i < N(); ++i)
            a[i] = {f[i], i};
        sort(a.begin() + 1, a.end());
        dfs(a[1].second, 0);
    }
    int run(ll lim)
    {
        Dsu dsu{N()};
        int l = a.size(), r = l - 1, ans = 0;
        while (l > 1)
        {
            auto [fx, x] = a[--l];
            for (int v : son[x])
                dsu.merge(x, v);
            while (l <= r && a[r].first - fx > lim)
            {
                auto [fy, y] = a[r--];
                --dsu.sz[dsu.root(y)];
            }
            ans = max(ans, dsu.sz[x]);
        }
        return ans;
    }
};

void solve_n_eq_1()
{
    int q, l;
    cin >> q;
    for (int i = 1; i <= q; ++i)
        cin >> l, cout << 1 << '\n';
}

void solve()
{
    int n;
    cin >> n;
    V<V<P<int, ll>>> e(n + 1);
    for (int i = 1; i <= n - 1; ++i)
    {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
    }
    if (n == 1)
        return solve_n_eq_1();
    Farthest far{e};
    int a = far.dfs(1, 0).second;
    int b = far.dfs(a, 0).second;
    FxCalculator fxc{e};
    fxc.dfs(a), fxc.dfs(b);
    Process ps{e, fxc.f};
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        ll l;
        cin >> l;
        cout << ps.run(l) << '\n';
    }
}

int main(void)
{
    int T = 1;
    // cin >> T;
    while (T--)
        solve();
}