#include <stdio.h>

int fun(int x, int y[])
{
    int cnt = 0;
    for (int i = 2; i <= x; ++i)
    {
        int flag = 1;
        for (int j = 2; j <= i / j; ++j)
        {
            if (i % j == 0)
            {
                flag = 0;
                break;
            }
        }
        if (flag)
            y[cnt++] = i;
    }
    return cnt;
}

int main(void)
{
    int n, a[1000];
    scanf("%d", &n);
    int cnt = fun(n, a);
    printf("%d\n", cnt);
    for (int i = 0; i < cnt; ++i)
        printf("%d%c", a[i], i == cnt - 1 ? '\n' : ' ');
    if (cnt == 0)
        putchar('\n');
    return 0;
}
