#include <stdio.h>

int main(void)
{
    int n, m;
    long long a[64];
    scanf("%d%d", &n, &m);
    int len = 1 << n;
    for (int i = 0; i < len; ++i)
        scanf("%lld", &a[i]);
    for (int i = 0; i < m; ++i)
    {
        for (int j = 0; j < len / 2; ++j)
            a[j] += a[len - 1 - j];
        len /= 2;
    }
    for (int i = 0; i < len; ++i)
        printf("%lld%c", a[i], i == len - 1 ? '\n' : ' ');
    return 0;
}
