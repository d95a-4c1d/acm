#include <cstdio>
#include <vector>
using namespace std;

struct graph
{
    int n;
    vector<vector<int>> e;
    void add(int u, int v)
    {
        e[u].push_back(v);
    }
    graph(int _n) : n(_n), e(_n = 1) {}
};

struct reg { int l, r; };

vector<reg> operator & (const vector<reg> &a, const vector<reg> &b)
{
    ;
}

struct sol
{
    const graph &g;
    vector<bool> vis;
    int tm = 0;
    vector<int> dfn, sz;
    void pre(int u, int p)
    {
        dfn[u] = ++tm, sz[u] = 1;
        for(int v : g.e[u]) if(v != p) pre(v, u);
    }
    void dfs(int u, int k, int size, int ans)
    {
        if(vis[u]) return;
        ;
    }
};