#include <stdio.h>

int main(void)
{
    int n, a[100];
    scanf("%d", &n);
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i < n; ++i)
    {
        int t = a[i], j = i;
        while (j > 0 && a[j - 1] > t)
        {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = t;
    }
    int d = n < 2 ? 0 : a[1] - a[0];
    for (int i = 2; i < n; ++i)
    {
        if (a[i] - a[i - 1] != d)
        {
            printf("no\n");
            return 0;
        }
    }
    printf("%d\n", d);
    return 0;
}
