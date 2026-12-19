#include <cstdio> 
const int hei = 1400, wode = 1400, t = 1400;
const int MAXN = hei+hei+wode+4+2+t+2;
// 0:山谷, 1:山峰
int dp[MAXN][MAXN][2];
// 0:从1到j 1:从n到j
int sum[MAXN][MAXN][2];

int main(void)
{
    int n, p;
    scanf("%d%d", &n, &p);
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
            if(i == 1) dp[i][j][0] = dp[i][j][1] = 1;
            else dp[i][j][0] = sum[i-1][j+1][1], dp[i][j][1] = sum[i-1][j-1][0];
        sum[i][1][0] = dp[i][1][0], sum[i][n][1] = dp[i][n][1];
        for(int j = 2; j <= n; j++) sum[i][j][0] = sum[i][j-1][0] + dp[i][j][0];
        for(int j = n-1; j >= 1; j--) sum[i][j][1] = sum[i][j+1][1] + dp[i][j][1];
    }
    return printf("%d", sum[n][n][0] + sum[n][1][1]), 0;
}