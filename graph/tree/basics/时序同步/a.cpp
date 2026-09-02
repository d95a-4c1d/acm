#include <cstdio>

const int MAXN = 5e5 + 114;

int head[2*MAXN], nxt[2*MAXN], to[2*MAXN], weight[2*MAXN], cnt;
long long dp[MAXN], deepest[MAXN], deep[MAXN];

int max(int a, int b) { return a > b ? a : b;}
void addedge(int u, int v, int w)
{
    nxt[++cnt] = head[u];
    to[cnt] = v, weight[cnt] = w;
    head[u] = cnt;
}
void dfs1(int u, int fa)
{
    deepest[u] = deep[u];
    for(int i = head[u]; i; i = nxt[i])
    {
        if(to[i] == fa) continue;
        deep[to[i]] = deep[u] + weight[i];
        dfs1(to[i], u);
        deepest[u] = max(deepest[u], deepest[to[i]]);
    }
}
void dfs2(int u, int fa)
{
    for(int i = head[u]; i; i = nxt[i])
    {
        if(to[i] == fa) continue;
        dfs2(to[i], u);
        dp[u] += dp[to[i]] + deepest[u] - deepest[to[i]];
    }
}
int main(void)
{
    int N, S;
    scanf("%d%d", &N, &S);
    for(int i = 2; i <= N; i++)
    {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        addedge(u, v, w);
        addedge(v, u, w);
    }
    dfs1(S, S);
    dfs2(S, S);
    printf("%lld", dp[S]);
}