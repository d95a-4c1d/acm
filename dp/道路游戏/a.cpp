#include <cstdio>
#include <cstring>

const int MAXN = 1e3 + 5;
int n, m, p;
int a[MAXN][MAXN], c[MAXN][MAXN], f[MAXN][MAXN];

void pre(void)
{
    memcpy(c, a, sizeof a);
    for(int i = 2; i <= n; i++)
        for(int j = 2; j <= m; j++)
            c[i][j] = c[i-1][j-1] + a[i][j];
    
}

int getsum(int i, int from, int to)
{
    return c[i + to - from][to] - c[i-1][from-1];
}

int max(int a, int b)
{
    return a > b ? a : b;
}
void dp(void)
{
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= m; j++)
        {
            for(int k = 1; k <= p; k++)
            {
                f[i][j] = max(f[i-1][j], f[i-1][j-k] + getsum(i, j-k+1, j));
            }
        }
    }
}