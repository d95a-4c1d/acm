#include <cstdio>
const int MAXN = 2e5 + 114;
long long dp[MAXN];
int a[MAXN];

int read(void)
{
    int ans; scanf("%d", &ans);
    return ans;
}

long long max(long long a, long long b)
{
    return a > b ? a : b;
}

long long max(long long a, long long b, long long c)
{
    return max(a, max(b, c));
}

int main(void)
{
    int T = read();
    while(T--)
    {
        int n = read();
        for(int i = 1; i <= n; i++)
        {
            a[i] = read();
        }
        dp[1] = a[1];
        dp[2] = max(a[1], a[2]);
        for(int i = 3; i <= n; i++)
        {
            dp[i] = max(a[i], dp[i-2] + a[i]);
        }
        long long max = -1e9 - 1;
        for(int i = n; i >= 1; i--)
        {
            if(dp[i] > max) max = dp[i];
        }

        printf("%lld\n", max);
    }
    return 0;
}