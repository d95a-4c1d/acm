#include <cstdio>
#include <cctype>
#include <functional>
#include <algorithm>
#include <vector>
#include <utility>
#define rep(i, l, r) for(int i = l, i##end = r; i <= i##end; ++i)
#define drep(i, r, l) for(int i = r, i##end = l; i >= i##end; --i)
#define fore(u, v) int v;for(edge *i = hd[u]; i && (v = i->to); i = i->nxt)
using namespace std;
typedef vector<pair<int, int>> vep;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0, ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 1e5 + 5;

int n, m;
array<int, MAXN> deep, ans;
array<vep, MAXN> addtag;
array<array<int, 20>, MAXN> fa;

struct edge
{
    int to;
    edge *nxt;
} e[2*MAXN], *hd[MAXN], *top = e;

void add(int u, int v)
{
    *top = {v, hd[u]};
    hd[u] = top++;
}

void LCAinit(int u = 1, int p = 1)
{
    fa[u][0] = p, deep[u] = deep[p] + 1;
    rep(k, 1, 19) fa[u][k] = fa[fa[u][k-1]][k-1];
    fore(u, v) if(v != p) LCAinit(v, u);
}

int LCA(int x, int y)
{
    if(deep[y] > deep[x]) swap(x, y);
    drep(k, 19, 0) if(deep[fa[x][k]] >= deep[y]) x = fa[x][k];
    if(x == y) return x;
    drep(k, 19, 0) if(fa[x][k] != fa[y][k])
        x = fa[x][k], y = fa[y][k];
    return fa[x][0];
}

void mdfy(int x, int y, int z)
{
    int lca = LCA(x, y);
    addtag[x].push_back({+1,z});
    addtag[lca].push_back({-1, z});
    addtag[y].push_back({+1, z});
    if(lca != 1) addtag[fa[lca][0]].push_back({-1, z});
}

auto cmp1 = [](const pair<int, int> &a, const pair<int, int> &b)
{
    return a.second < b.second;
};

auto cmp2 = [](const pair<int, int> &a, const pair<int, int> &b)
{
    if(a.first != b.first) return a.first < b.first;
    return a.second > b.second;
};

void vitural_merge(vep &a, vep &b)
{
    if(a.size() < b.size()) a.swap(b);
    if(b.empty()) return;
    a.insert(a.end(), b.begin(), b.end());
    b.clear();
}

void liquidate(vep &a)
{
    if(a.empty()) return;
    std::sort(a.begin(), a.end(), cmp1);
    vep curr;
    for(auto i : a)
    {
        if(curr.empty() || curr.back().second != i.second) curr.push_back(i);
        else curr.back().first += i.first;
    }
    std::sort(curr.begin(), curr.end(), cmp2);
    a = curr;
}

void solve(int u = 1, int p = 1)
{
    fore(u, v) if(v != p)
        solve(v, u), vitural_merge(addtag[u], addtag[v]);
    liquidate(addtag[u]);
    if(!addtag[u].empty()) ans[u] = addtag[u].back().second;
    else ans[u] = 0;
}

int main(void)
{
    rep(i, 2, (n = rd(), m = rd(), n))
    {
        int u = rd(), v = rd();
        add(u, v), add(v, u);
    }
    LCAinit();
    rep(i, 1, m)
    {
        int x = rd(), y = rd(), z = rd();
        mdfy(x, y, z);
    }
    solve();
    rep(i, 1, n) printf("%d\n", ans[i]);
    return 0;
}