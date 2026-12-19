#include <stdio.h>

unsigned char vis[100001];

int main(void)
{
    int n;
    long long ans = 0;
    scanf("%d", &n);
    if (n < 2 || n > 100000)
    {
        printf("0\n");
        return 0;
    }
    for (int i = 2; i <= n; ++i)
    {
        if (vis[i])
            continue;
        ans += i;
        if (i <= n / i)
        {
            for (int j = i * i; j <= n; j += i)
                vis[j] = 1;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
