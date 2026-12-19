#include <stdio.h>

int main(void)
{
    int m, n, a[16] = {0};
    scanf("%d%d", &m, &n);
    for (int i = 0; i < m * n; ++i)
    {
        int t;
        scanf("%d", &t);
        ++a[t];
    }
    for (int i = 0; i < 16; ++i)
    {
        if (a[i])
            printf("%d %d\n", i, a[i]);
    }
    return 0;
}
