#include <stdio.h>

unsigned long long fact(int n)
{
    if (n <= 1)
        return 1;
    return n * fact(n - 1);
}

int main(void)
{
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        printf("%llu%c", fact(i), i == n ? '\n' : ' ');
    return 0;
}
