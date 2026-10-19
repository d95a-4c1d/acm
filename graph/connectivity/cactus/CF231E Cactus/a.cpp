#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <cassert>
#include <numeric>
using namespace std;

template <typename T>
using V = vector<T>;
using Graph = V<V<int>>;
template <typename T1, typename T2>
using P = pair<T1, T2>;
using Es = V<P<int, int>>;

#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()

Graph make_graph(int N, const Es &es)
{
    Graph g(N);
    V<int> d(N);
    for (auto [u, v] : es)
        ++d[u], ++d[v];
    for (int i = 0; i < N; ++i)
        g[i].reserve(d[i]);
    for (auto [u, v] : es)
    {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    return g;
}

struct Tarjan
{
    const Graph &e;
    int N;
    Tarjan(const Graph &g) : e(g), N(sz(g)) {}

    int ts, bcc_cnt;
    V<int> low, dfn, stk;
    Es es;
    void dfs(void)
    {
        ts = 0, bcc_cnt = 0;
        low.assign(N, 0);
        dfn.assign(N, 0);
        stk.clear();
        es.clear();
        dfs(1, -1);
    }
    void dfs(int u, int p)
    {
        low[u] = dfn[u] = ++ts;
        stk.push_back(u);
        for (int v : e[u])
        {
            if (v == p)
                continue;
            if (dfn[v])
            {
                low[u] = min(low[u], dfn[v]);
                continue;
            }
            dfs(v, u);
            if (low[v] >= low[u])
            {
                int id = bcc_cnt++;
                while (stk.back() != u)
                    es.push_back({stk.back(), N + id}), stk.pop_back();
                es.push_back({u, N + id});
            }
            low[u] = min(low[u], low[v]);
        }
    }

    Graph run(void)
    {
        return dfs(), make_graph(N + bcc_cnt, es);
    }

    static void smoke(void)
    {
        Es es({{1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 2}, {3, 6}, {4, 7}});
        Graph g = make_graph(8, es);
        Graph e = Tarjan(g).run();
        for (int i = 1; i < sz(e); ++i)
        {
            for (int v : e[i])
            {
                if (i < sz(g))
                    cout << i;
                else
                    cout << '*' << i - sz(g);
                cout << ' ';
                if (v < sz(g))
                    cout << v;
                else
                    cout << '*' << v - sz(g);
                cout << '\n';
            }
        }
    }
};

struct LCA
{
    const Graph &e;
    int N, root;
    LCA(int root_, const Graph &g) : e(g)
    {
        N = sz(g);
        root = root_;
        dfs();
    }

    V<int> fa, dep, top;
    void dfs(void)
    {
        fa.resize(N);
        dep.resize(N);
        top.resize(N);
        iota(all(top), 0);
        dfs(root, -1, 0);
    }
    int dfs(int u, int p, int d)
    {
        int hv = -1, szhv = 0, szu = 1;
        dep[u] = d, fa[u] = p;
        for (int v : e[u])
        {
            if (v == p)
                continue;
            int szv = dfs(v, u, d + 1);
            szu += szv;
            if (szv > szhv)
                hv = v, szhv = szv;
        }
        if (hv != -1)
            top[hv] = u;
        return szu;
    }
    int ftop(int u)
    {
        return top[u] == u ? u : top[u] = ftop(top[u]);
    }
    int f(int x, int y)
    {
        int topx = ftop(x), topy = ftop(y);
        if (dep[topx] < dep[topy])
            swap(x, y), swap(topx, topy);
        return topx == topy ? (dep[x] < dep[y] ? x : y) : f(fa[topx], y);
    }
    int operator()(int x, int y) { return f(x, y); }

    static void smoke(void)
    {
        Es es{{1, 2}, {1, 3}, {2, 4}, {2, 5}};
        Graph g = make_graph(6, es);
        LCA lca(1, g);
        cout << lca(5, 3) << endl;
        assert(lca(5, 3) == 1);
    }
};

struct PreSum
{
    int N, lim;
    const Graph &e;
    PreSum(int lim_, const Graph &g) : N(sz(g)), lim(lim_), e(g) {}
    V<int> sum;
    void dfs(void)
    {
        sum.assign(N, 0);
        dfs(1, -1);
    }
    void dfs(int u, int p)
    {
        if (u != 1)
            sum[u] = sum[p];
        sum[u] += (u >= lim && sz(e[u]) > 2);
        for (int v : e[u])
            if (v != p)
                dfs(v, u);
    }
    V<int> run(void)
    {
        return dfs(), sum;
    }
};

const int MOD = 1e9 + 7;
int qpow2(int k)
{
    int x = 1, tmp = 2;
    while (k)
    {
        if (k & 1)
            x = x * tmp % MOD;
        tmp = tmp * tmp % MOD;
        k >>= 1;
    }
    return x;
}

struct Solution
{
    void run(void)
    {
        int n, m;
        cin >> n >> m;
        Es es(m);
        for (auto &[u, v] : es)
            cin >> u >> v;

        auto g = make_graph(n + 1, es);
        auto e = Tarjan(g).run();
        auto sum = PreSum(n + 1, e).run();
        LCA lca(1, e);

        int k;
        cin >> k;
        for (int i = 1; i <= k; ++i)
        {
            int x, y;
            cin >> x >> y;
            int u = lca(x, y);
            int ans = sum[x] + sum[y] - sum[lca.fa[u]];
            cout << qpow2(ans) << '\n';
        }
    }
};

void smoke(void)
{
    // Tarjan::smoke();
    // LCA::smoke();
    assert(qpow2(10) == 1024);
    exit(0);
}

int main(void)
{
    // smoke();
    freopen("a.in", "r", stdin);
    Solution s;
    s.run();
}