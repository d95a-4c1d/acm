#include <stdio.h>

int main(void)
{
    int t;
    scanf("%d", &t);
    while (t--)
    {
        int n, flag = 1;
        scanf("%d", &n);
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                int a;
                scanf("%d", &a);
                if (i > j && a != 0)
                    flag = 0;
            }
        }
        printf("%s\n", flag ? "YES" : "NO");
    }
    return 0;
}
