#include <stdio.h>

int a[100][100];

int main(void)
{
    int m, n;
    scanf("%d%d", &m, &n);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            scanf("%d", &a[i][j]);
    for (int i = 0; i < m; ++i)
    {
        int col = 0, flag = 1;
        for (int j = 1; j < n; ++j)
        {
            if (a[i][j] < a[i][col])
                col = j;
        }
        for (int j = 0; j < m; ++j)
        {
            if (a[j][col] > a[i][col])
                flag = 0;
        }
        if (flag)
        {
            printf("%d %d %d\n", i, col, a[i][col]);
            return 0;
        }
    }
    printf("no\n");
    return 0;
}
