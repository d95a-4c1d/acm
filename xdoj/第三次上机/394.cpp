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
    printf("%d\n", (a[(n - 1) / 2] + a[n / 2]) / 2);
    return 0;
}
