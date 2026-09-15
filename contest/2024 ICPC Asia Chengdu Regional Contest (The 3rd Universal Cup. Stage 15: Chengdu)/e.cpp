#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

const int P = 998244353;
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
using pii = pair<int, int>;
using vi = vector<int>;
using vvi = vector<vi>;

int qpow(int x, int k)
{
    int ans = 1;
    while (k)
    {
        if (k & 1)
            ans = 1ll * ans * x % P;
        k >>= 1, x = 1ll * x * x % P;
    }
    return ans;
}

struct Graph
{
    int n;
    vvi e;
    const vi &operator[](int idx) const { return e[idx]; }
    Graph(int n_, vector<pii> edges) : n(n_), e(n + 1)
    {
        for (auto [u, v] : edges)
        {
            e[u].push_back(v);
            e[v].push_back(u);
        }
    }
};

struct LCA
{
    const Graph &g;
    const int lgn;
    vi dep;
    vvi anc;
    LCA(const Graph &g_)
        : g(g_),
          lgn(__lg(g.n) + 1),
          dep(g.n + 1),
          anc(g.n + 1, vi(lgn))
    {
        dfs(1, 0, 0);
    }

    void dfs(int u, int p, int d)
    {
        anc[u][0] = p, dep[u] = d;
        for (int k = 1; k < lgn; ++k)
            anc[u][k] = anc[anc[u][k - 1]][k - 1];
        for (int v : g[u])
            if (v != p)
                dfs(v, u, d + 1);
    }

    int operator()(int x, int y)
    {
        if (dep[x] < dep[y])
            swap(x, y);
        int delta = dep[x] - dep[y];
        for (int k = 0; k < lgn; ++k, delta >>= 1)
            if (delta & 1)
                x = anc[x][k];
        if (x == y)
            return x;
        for (int k = lgn - 1; k >= 0; --k)
            if (anc[x][k] != anc[y][k])
                x = anc[x][k], y = anc[y][k];
        return anc[x][0];
    }
};

struct DP
{
    const Graph &e;
    vi f, g;

    DP(Graph &g_) : e(g_), f(e.n + 1), g(e.n + 1)
    {
        dfsf(1, 0);
        dfsg(1, 0);
    }

    void dfsf(int u, int p)
    {
        f[u] = 1;
        for (int v : e[u])
            if (v != p)
                dfsf(v, u), f[u] = 1ll * f[u] * (1 + f[v]) % P;
    }

    void dfsg(int u, int p)
    {
        g[u] = u == 1 ? 0 : g[u];
        vector<int> child;
        for (int v : e[u])
            if (v != p)
                child.push_back(v);
        int m = child.size();
        vi pre(m + 1, 1), suf(m + 1, 1);
        for (int i = 0; i < m; ++i)
            pre[i + 1] = 1ll * pre[i] * (1 + f[child[i]]) % P;
        for (int i = m - 1; i >= 0; --i)
            suf[i] = 1ll * suf[i + 1] * (1 + f[child[i]]) % P;
        for (int i = 0; i < m; ++i)
        {
            int v = child[i];
            g[v] = 1ll * (1 + g[u]) % P * pre[i] % P * suf[i + 1] % P;
            dfsg(v, u);
        }
    }
};

struct Diff
{
    const Graph &e;
    const DP &dp;
    vi sf;
    Diff(const Graph &g, const DP &dp_)
        : e(g), dp(dp_), sf(e.n + 1) { dfs(1, 0); }

    void dfs(int u, int p)
    {
        sf[u] = u == 1 ? dp.f[u] : (sf[p] + dp.f[u]) % P;
        for (int v : e[u])
            if (v != p)
                dfs(v, u);
    }
};

void solve(void)
{
    int n, q;
    cin >> n >> q;
    vector<pii> edges;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        edges.push_back({i, p});
    }
    Graph g(n, edges);
    DP dp(g);
    Diff df(g, dp);
    LCA lca(g);
    for (int i = 0; i < q; ++i)
    {
        int u, v;
        cin >> u >> v;
        int w = lca(u, v);
        int ans1 = (df.sf[u] - df.sf[w] + P) % P;
        int ans2 = (df.sf[v] - df.sf[w] + P) % P;
        int ans3 = 1ll * dp.f[w] * (1 + dp.g[w]) % P;
        cout << ((ans1 + ans2) % P + ans3) % P << '\n';
    }
}

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
        solve();
}
