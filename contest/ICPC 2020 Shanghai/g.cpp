#include <cstdio>

int main(void)
{
    int n;
    scanf("%d", &n);
    int p = n / 3;
    long long ans = 1ll * p * (p + 1) + 1ll * p * n - 1ll * 3 * p * (p + 1) / 2;
    printf("%lld", ans);
    return 0;
}