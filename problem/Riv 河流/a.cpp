#include <cstdio>
//#include <vector>

int max(int a, int b){ return a > b ? a : b;}
const int MAXN = 3e5 + 114;
int len[MAXN], cnt[MAXN], input[MAXN][2], head[MAXN], *e, n;
void read(void)
{
    scanf("%d", &n);
    for(int i = 2; i <= n; ++i)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        input[i][0] = u, input[i][1] = v;
        ++len[u], ++len[v];
    }
    int esize = 0;
    for(int i = 1; i <= n; ++i)
    {
        head[i] = esize;
        esize += len[i];
    }
    e = new int[esize];
    for(int i = 2; i <= n; ++i)
    {
        int u = input[i][0], v = input[i][1];
        e[head[u] + (cnt[u]++)] = v, e[head[v] + (cnt[v]++)] = u;
    }
}
int dp[MAXN];
void dfs(int u, int fa){
    dp[u] = 0;
    int i = 0;
    for(int *v = &e[head[u]]; i < len[u]; ++i, ++v) if(*v != fa) dfs(*v, u), dp[u] += dp[*v] + 1;
    dp[u] = max(dp[u] - k, 0);
}
int main(void){
    scanf("%d", &n);
    for(int i = 2; i <= n; i++) scanf("%d%d", &x, &y), e[x].push_back(y), e[y].push_back(x);
    for(int i = 2; i <= n; i++) maxsize = max(maxsize, e[i].size() - 1);
    for(l = e[1].size(), r = n; l < r; k = m = (l + r) / 2, dfs(1, 1), dp[1] <= 0 ? r = m : l = m + 1) ;
    return printf("%d\n", l), 0;
}