#include <stdio.h>

int main(void)
{
    unsigned long long n;
    int minn = 9, maxn = 0;
    scanf("%llu", &n);
    do
    {
        int t = n % 10;
        if (t < minn)
            minn = t;
        if (t > maxn)
            maxn = t;
        n /= 10;
    } while (n);
    printf("%d %d\n", maxn, minn);
    return 0;
}
