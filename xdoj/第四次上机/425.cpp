#include <stdio.h>

long long a[51] = {1};

int main(void)
{
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        a[i] = a[i - 1];
        if (i >= 3)
            a[i] += a[i - 3];
    }
    printf("%lld\n", a[n]);
    return 0;
}
