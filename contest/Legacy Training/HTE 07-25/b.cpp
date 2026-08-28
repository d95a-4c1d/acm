#include <cstdio>
#include <vector>
struct edge{int v, w;};
const int MAXN = 3e3 + 5;
const int INF  = 0x3f3f3f3f;
std::vector<edge> e[MAXN];
void addedge(int u, int v, int w){e[u].push_back({v, w});}
int min(int a, int b){return a < b ? a : b;}
int dp[MAXN][MAXN][3], n, m; // m is k in problem.
void dfs(int u, int fa)
{
    for(auto i : e[u])
    {
        if(i.v == fa) continue;
        dfs(i.v, u);
        for(int j = m; j >= 0; j--)
        {
            dp[u][j][0] = dp[u][j][1] = dp[u][j][2] = INF;
            for(int k = 0; k <= m; k++)
            {
                dp[u][j][0] = min(dp[u][j][0], dp[u][j-k][0] + dp[i.v][k][0]);
                dp[u][j][1] = min(dp[u][j][1], dp[u][j-k][1] + dp[i.v][k][0]);
            }
        }
    }
}