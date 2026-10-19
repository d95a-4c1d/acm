#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

template <typename T>
using V = vector<T>;
using Graph = V<V<int>>;
template <typename T1, typename T2>
using P = pair<T1, T2>;
using Es = V<P<int, int>>;

#define sz(x) (int)x.size()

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
                int id = bcc_cnt++, x;
                do
                {
                    x = stk.back(), stk.pop_back();
                    es.push_back({x, N + id});
                } while (x != u);
            }
        }
    }

    Graph run(void)
    {
        dfs();
        return make_graph(N, es);
    }
};

struct LCA
{
    const Graph &e;
    int N, root;
    LCA(int root_, const Graph &g) : e(g), N(sz(g)), root(root_) {}

    V<int> fa, sz, hv, dep;
    void dfs1(void)
    {
        fa.resize(N);
        sz.assign(N, 1);
        hv.assign(N, -1);
        dep.resize(N);
        dfs1(root, -1, 0);
    }
    void dfs1(int u, int p, int d)
    {
        fa[u] = p, dep[u] = d;
        for (int v : e[u])
        {
            if (v == p)
                continue;
            dfs1(v, u, d + 1);
            if (hv[u] == -1 || sz[v] > sz[hv[u]])
                hv[u] = v;
        }
    }

    V<int> top, dfn;
    int ts;
    void dfs2(void)
    {
        top.resize(N);
        dfn.resize(N);
        ts = 0;
    }
    void dfs2(int u, int utop)
    {
        top[u] = utop, dfn[u] = ++ts;
        if (~hv[u])
            dfs2(hv[u], utop);
        for (int v : e[u])
        {
            if (v == p || v == hv[u])
                continue;
        }
    }
};

struct Solution
{
    void run(void)
    {
        int n, m;
        cin >> n >> m;
        Es es(m);
        for (auto &[u, v] : es)
            cin >> u >> v;
        Graph g = make_graph(n + 1, es);
        ;
    }
};