#include <cstdio>
#include <vector>

const int MAXN = 5e5+114;
const int INF  = 0x3f3f3f3f;

int vis[MAXN], fa[MAXN], dp[MAXN][2]; // 0: good, 1: bad.
std::vector<int> son[MAXN];
int root, bottom;

int max(int a, int b){ return a > b ? a : b; }

void addson(int s, int p)
{
    son[p].push_back(s);
    fa[s] = p;
}

void find_root(int u)
{
    int curr = u;
    while(!vis[curr])
    {
        vis[curr] = 1;
        curr = fa[curr];
    }
    root = curr;
}

void dfs(int u)
{
    vis[u] = 1;
    if(dp[u][1] != -INF) dp[u][1] = 1;
    if(dp[u][0] != -INF) dp[u][0] = 0;
    for(auto v : son[u])
    {
        if(v == root) continue;
        dfs(v);
        if(dp[u][1] != -INF) dp[u][1] += dp[v][0];
        if(dp[u][0] != -INF) dp[u][0] += max(dp[v][0], dp[v][1]);
    }
}

int solve(int u)
{
    find_root(u);
    int ans = -INF;
    bottom = fa[root];
    dp[bottom][0] = -INF;
    dfs(root);
    ans = max(ans, dp[root][0]);
    dp[bottom][0] = 0;
    dp[bottom][1] = -INF;
    dfs(root);
    ans = max(ans, dp[root][1]);
    ans = max(ans, dp[root][0]);
    return ans;
}

int main(void)
{
    int n;
    scanf("%d", &n);
    for(int i = 1; i <= n; i++)
    {
        int t;
        scanf("%d", &t);
        addson(i, t);
    }
    int ans = 0;
    for(int i = 1; i <= n; i++)
    {
        if(!vis[i])
        {
            int x = solve(i);
            ans += x;
        }
    }
    return printf("%d", ans), 0;
}