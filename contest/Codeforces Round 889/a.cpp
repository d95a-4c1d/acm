#include <cstdio>

int main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        int n;
        scanf("%d", &n);
        int cnt = 0;
        for(int i = 1; i <= n; i++)
        {
            int a;
            scanf("%d", &a);
            if(a == i) cnt++;
        }
        printf("%d\n", (cnt+1) / 2);
    }
    return 0;
}