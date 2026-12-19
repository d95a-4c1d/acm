#include <stdio.h>

int fib(int n)
{
    int a = 7, b = 11;
    if (n == 0)
        return a;
    for (int i = 1; i < n; ++i)
    {
        int t = a + b;
        a = b;
        b = t;
    }
    return b;
}

int main(void)
{
    int n;
    scanf("%d", &n);
    printf("%d\n", fib(n));
    return 0;
}
