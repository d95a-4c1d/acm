#include <stdio.h>

int a[100][100];

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            scanf("%d", &a[i][j]);
    for (int i = m - 1; i >= 0; --i)
    {
        for (int j = 0; j < n; ++j)
            printf("%d%c", a[j][i], j == n - 1 ? '\n' : ' ');
    }
    return 0;
}
