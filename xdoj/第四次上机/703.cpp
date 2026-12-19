#include <stdio.h>

int gcd(int a, int b)
{
    while (b)
    {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main(void)
{
    int n, prev;
    long long sum = 0;
    scanf("%d%d", &n, &prev);
    for (int i = 1; i < n; ++i)
    {
        int t;
        scanf("%d", &t);
        sum += prev / gcd(prev, t) * t;
        prev = t;
    }
    printf("%lld\n", sum);
    return 0;
}
