#include <cstdio>
#include <vector>
struct node{int v, w;};
const int MAXN = 1e2 + 5;
std::vector<node> e[MAXN];
void addedge(int u, int v, int w) {e[u].push_back({v, w});}
int max(int a, int b){ return a > b ? a : b;}
int a[MAXN], f[MAXN][MAXN], N, Q;
void predfs(int u, int fa)
{
    for(auto i : e[u]) if(i.v != fa) predfs(i.v, u), a[i.v] = i.w;
}
void dfs(int u, int fa)
{
    for(auto i : e[u])
    {
        if(i.v == fa) continue;
        dfs(i.v, u);
        for(int j = Q; j >= 1; j--)
        {
            for(int k = 0; k < j; k++)
            {
                f[u][j] = max(f[u][j], f[u][j-k-1] + f[i.v][k]);
            }
        }
    }
    for(int i = 0; i <= Q; i++) f[u][i] += a[u];
}

int main(void)
{
    scanf("%d%d", &N, &Q);
    for(int i = 2; i <= N; i++)
    {
        int u, v, w; scanf("%d%d%d", &u, &v, &w);
        addedge(u, v, w), addedge(v, u, w);
    }
    predfs(1, 1);
    dfs(1, 1);
    printf("%d\n", f[1][Q]);
    return 0;
}