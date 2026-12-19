#include <cstdio>
#include <cfloat>

const int MAXV = 300+5;
const int MAXN = 2000 + 5;
const int INF  = 0x3f3f3f3f;

double dis[MAXV][MAXV];
double dp[MAXN][MAXN][2];
int c[MAXN], d[MAXN], k[MAXN];

template<typename T> T min(T a, T b){ return a < b ? a : b;}

int main(void)
{
    int n, m, v, e; scanf("%d%d%d%d", &n, &m, &v, &e);
    for(int i = 1; i <= n; i++) scanf("%d", &c[i]);
    for(int i = 1; i <= n; i++) scanf("%d", &d[i]);
    for(int i = 1; i <= n; i++) scanf("%lf", &k[i]);
    for(int x = 1; x <= v; x++)
        for(int y = 1; y <= v; y++)
            if(x != y) dis[x][y] = DBL_MAX;
            else dis[x][y] = 0.0;
    for(int i = 1; i <= e; i++)
    {
        int a, b, w; scanf("%d%d%d", &a, &b, &w);
        dis[a][b] = dis[b][a] = (double)w;
    }
    for(int k = 1; k <= v; k++)
        for(int i = 1; i <= v; i++)
            for(int j = 1; j <= v; j++)
                dis[i][j] = min(dis[i][j], dis[i][k] + dis[k][j]);

    // DP，启动！
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= m; j++) dp[i][j][0] = dp[i][j][1] = DBL_MAX;
    dp[1][0][0] = dp[1][1][1] = 0.0;
    for(int i = 1; i <= n; i++)
    {
        dp[i][0][0] = dp[i-1][0][0] + dis[c[i-1]][c[i]];
        for(int j = 1; j <= m; j++)
        {
            dp[i][j][0] = min(dp[i-1][j][0] + dis[c[i-1]][c[i]],
                dp[i-1][j][1] +
                k[i-1]*dis[d[i-1]][c[i]] +
                (1-k[i-1])*dis[c[i-1]][c[i]]
            );

            dp[i][j][1] = min(dp[i-1][j-1][0] + k[i]*dis[c[i-1]][d[i]] + (1-k[i])*dis[c[i-1]][c[i]],
                dp[i-1][j-1][1] +
                k[i-1]*k[i]*dis[d[i-1]][d[i]] + k[i-1]*(1-k[i])*dis[d[i-1]][c[i]] +
                (1-k[i-1])*k[i]*dis[c[i-1]][d[i]] + (1-k[i-1])*(1-k[i])*dis[c[i-1]][c[i]]
            );
        }
    }

    return printf("%.2f", min(dp[n][m][0], dp[n][m][1])), 0;
}