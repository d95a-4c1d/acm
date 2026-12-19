#include <cstdio>
#include <vector>
const int MAXN = 1e5 + 114;
std::vector<int> e[MAXN];
int f[MAXN], d[MAXN], n, x, y, u, v, r;
void add(int u, int v){ e[u].push_back(v); }
int max(int a, int b){ return d[a] > d[b] ? a : b; }
int predfs(int u, int fa)
{
    int ans = u;
    d[u] = d[fa] + 1;
    for(int v : e[u]) if(v != fa) ans = max(predfs(v, u), ans);
    return ans;
}
void dfs(int u, int fa)
{
    if(e[u].size() == 1 && u != r) return f[u] = 0, void();
    f[u] = (u == 1 ? (e[u].size() - 1) * y + x : (e[u].size() - 2) * y + x);
    for(int v : e[u]) if(v != fa) dfs(v, u), f[u] += f[v];
}
int main(void)
{
    scanf("%d%d%d", &n, &x, &y);
    for(int i = 2; i <= n; i++) scanf("%d%d", &u, &v), add(u, v), add(v, u);
    r = predfs(1, 1);
    dfs(r, r);
    return printf("%d\n", f[r]), 0;
}