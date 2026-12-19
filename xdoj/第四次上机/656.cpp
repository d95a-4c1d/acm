#include <stdio.h>

int main(void)
{
    int n;
    long long fact = 1, sum = 0;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        fact *= i;
        sum += fact;
    }
    printf("%lld\n", sum);
    return 0;
}
