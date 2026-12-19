#include <cstdio>
#include <vector>
const int MAXN = 1e6 + 114;
std::vector<int>e[MAXN];
int size[MAXN], f[MAXN];
void add(int u, int v){ e[u].push_back(v); }
void predfs(int u, int fa){
    size[u] = 1;
    if(e[u].size() == 1 && u != 1) return;
    for(int v:e[u])if(v!=fa)predfs(v,u),size[u]+=size[v],f[u]+=f[v]+size[v];
}
int max, maxp;
void dfs(int u, int fa){
    if(u != 1) f[u] = f[fa] - 2 * size[u] + size[fa];
    if(f[u] > max) max = f[u], maxp = u;
    for(int v : e[u]) if(v != fa) dfs(v, u);
}
int main(void){
    int n, u, v; scanf("%d", &n);
    for(int i = 2; i <= n; i++) scanf("%d%d",&u, &v), add(u, v), add(v, u);
    predfs(1, 1), dfs(1, 1);
    return printf("%d\n", maxp), 0;
}