#include <stdio.h>

int main(void)
{
    int n, a[10] = {1};
    scanf("%d", &n);
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j <= i; ++j)
            printf("%d%c", a[j], j == i ? '\n' : ' ');
        for (int j = i + 1; j > 0 && j < n; --j)
            a[j] += a[j - 1];
    }
    return 0;
}
