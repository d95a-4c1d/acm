#include <iostream>
#include <algorithm>
#include <vector>
#include <forward_list>
using namespace std;
typedef long long ll;
#define rep(i, l, r) for(int i = l, i##end = r; i < i##end; ++i)
#define drep(i, r, l) for(int i = r - 1, i##begin = l; i >= i##begin; --i)

const int MAXM = 2*2e5 + 5;
const int MAXN = 2e5 + 5;
const int LGMAXN = 21;
const ll INF = 0x3f3f3f3f3f3f3f3f;

// Graph
int n, q, k;
ll val[MAXN];
forward_list<int> e[MAXN];
void add(int u, int v)  {e[u].push_front(v);}

// LCA
int fa[MAXN][LGMAXN], deep[MAXN], ms[MAXN];
void dfs1(int u, int p)
{
    fa[u][0] = p, deep[u] = deep[p] + 1;
    for(int v : e[u]) if(v != p)
    {
        dfs1(v, u);
        if(!ms[u] || val[v] < val[ms[u]])
            ms[u] = v;
    }
}
void LCAinit(void)
{
    rep(k, 1, LGMAXN)
        rep(i, 1, n + 1)
            fa[i][k] = fa[fa[i][k-1]][k-1];
}
int LCA(int x, int y)
{
    if(deep[x] < deep[y]) swap(x, y);
    drep(k, LGMAXN, 0)
        if(deep[fa[x][k]] >= deep[y])
            x = fa[x][k];
    if(x == y) return x;
    drep(k, LGMAXN, 0)
        if(fa[x][k] != fa[y][k])
            x = fa[x][k], y = fa[y][k];
    return fa[x][0];
}

// DP
ll f[MAXN], g[MAXN];
ll dp(int s, int t)
{
    int p = LCA(s, t);
    vector<int> a;
    for(int v = s; v != p; v = fa[v][0])
        a.push_back(v);
    vector<int> tmp;
    for(int v = t; v != p; v = fa[v][0])
        tmp.push_back(v);
    a.push_back(p);
    a.insert(a.end(), tmp.rbegin(), tmp.rend());
    f[0] = val[a[0]], g[0] = INF;
    rep(i, 1, a.size())
    {
        f[i] = INF;
        rep(j, 1, k + 1) if(i - j >= 0)
            f[i] = min(f[i], f[i - j]);
        if(k == 3 && i - 2 >= 0)
            f[i] = min(f[i], g[i - 2]);
        f[i] += val[a[i]];
        if(k == 3)
        {
            if(i - 2 >= 0) g[i] = min(f[i-2], g[i-1]) + val[ms[a[i]]];
            else g[i] = INF;
        }
    }
    return f[a.size() - 1];
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);

    cin >> n >> q >> k;
    rep(i, 1, n + 1) cin >> val[i];
    val[0] = INF;
    rep(i, 2, n + 1)
    {
        int u, v;
        cin >> u >> v;
        add(u, v), add(v, u);
    }
    dfs1(1, 1);
    LCAinit();
    while(q--)
    {
        int s, t;
        cin >> s >> t;
        cout << dp(s, t) << '\n';
    }
    return 0;
}