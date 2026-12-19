#include <stdio.h>

int a[100][100];

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            scanf("%d", &a[i][j]);
    for (int i = 0; i < m; ++i)
    {
        for (int j = n - 1; j >= 0; --j)
            printf("%d%c", a[j][i], j == 0 ? '\n' : ' ');
    }
    return 0;
}
