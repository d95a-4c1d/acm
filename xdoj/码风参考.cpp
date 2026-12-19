/*
除了注释已经写好的语句，不要在代码中加入任何说明性注释
平台提交只支持C++，但是实际上这是C语言程序设计课，所以在cpp文件里写C代码即可
*/


#include <stdio.h>

unsigned char vis[10240];

int main(void)
{
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; ++i)
    {
        int a;
        scanf("%d", &a);
        if (vis[a])
        {
            printf("0\n");
            return 0;
        }
        vis[a] = 1;
    }
    int prev = 0, minn = 10001;
    for (int i = 1; i <= 10000; ++i)
    {
        if (!vis[i])
        {
            continue;
        }
        if (!prev)
        {
            prev = i;
            continue;
        }

        if (i - prev < minn)
            minn = i - prev;
        prev = i;
    }
    printf("%d\n", minn);
    return 0;
}