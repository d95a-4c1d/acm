#include <stdio.h>

int main(void)
{
    int n, t, rev = 0, sum = 0;
    scanf("%d", &n);
    t = n;
    do
    {
        rev = rev * 10 + t % 10;
        sum += t % 10;
        t /= 10;
    } while (t);
    if (rev == n)
        printf("%d\n", sum);
    else
        printf("no\n");
    return 0;
}
