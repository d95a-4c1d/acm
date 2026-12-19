#include <stdio.h>

unsigned char vis[1001];

int main(void)
{
    int n, first = 1;
    scanf("%d", &n);
    for (int i = 0; i < n; ++i)
    {
        int t;
        scanf("%d", &t);
        vis[t] = 1;
    }
    for (int i = 0; i <= 1000; ++i)
    {
        if (vis[i])
        {
            if (!first)
                putchar(' ');
            printf("%d", i);
            first = 0;
        }
    }
    putchar('\n');
    return 0;
}
