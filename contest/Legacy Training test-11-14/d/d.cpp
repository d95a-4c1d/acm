#include <cmath>
#include <cstdio>
#include <array>
#include <vector>
#include <algorithm>
using namespace std;

const int LG = 20;

struct graph
{
    int n;
    vector<vector<int>> e;
    graph(int _n) : n(_n), e(_n+1) {}
    void add(int u, int v) {e[u].push_back(v);}
};

struct LCA
{
    const graph &g;
    int rt;
    vector<int> dep;
    vector<array<int, LG>> fa;
    void dfs(int u, int p)
    {
        fa[u][0] = p, dep[u] = dep[p] + 1;
        for(int k = 1; k < LG; ++k)
            fa[u][k] = fa[fa[u][k-1]][k-1];
        for(int v : g.e[u]) if(v != p) dfs(v, u);
    }
    LCA(const graph &_g, int _rt) :
        g(_g), rt(_rt), dep(_g.n + 1),
        fa(_g.n + 1, {0}) {dfs(rt, 0);}
    int lca(int x, int y) const
    {
        if(dep[x] < dep[y]) swap(x, y);
        for(int k = LG - 1; k >= 0; --k)
            if(dep[fa[x][k]] >= dep[y]) x = fa[x][k];
        if(x == y) return x;
        for(int k = LG - 1; k >= 0; --k)
            if(fa[x][k] != fa[y][k]) x = fa[x][k], y = fa[y][k];
        return fa[x][0];
    }
};

struct home
{
    const graph &g;
    const LCA m;
    const vector<int> &pth;
    vector<int> v, sum;
    void path(int from, int to)
    {
        int lca = m.lca(from, to);
        ++v[from], ++v[to], --v[lca], --v[m.fa[lca][0]];
        --v[to], ++v[m.fa[to][0]];
    }
    void dfs(int u, int p)
    {
        sum[u] = v[u];
        for(int v : g.e[u]) if(v != p)
            dfs(v, u), sum[u] += sum[v];
    }
    home(const graph &_g, const vector<int> &_pth) :
        g(_g), m(_g, 1), pth(_pth), v(_g.n+1), sum(_g.n+1)
    {
        for(int i = 0; i < (int)pth.size() - 1; ++i)
            path(pth[i], pth[i + 1]);
        dfs(1, 1);
    }
};

int main(void)
{
    int n;
    scanf("%d", &n);
    vector<int> path(n);
    for(int &i : path) scanf("%d", &i);
    graph g(n);
    for(int i = 2; i <= n; ++i)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        g.add(u, v), g.add(v, u);
    }
    auto ans = home(g, path).sum;
    for(int i = 1; i <= n; ++i) printf("%d\n", ans[i]);
    return 0;
}