#include <cstdio>
#include <algorithm>

int a[100];
int main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        int n;
        scanf("%d", &n);
        int minp = 0;
        int minpcnt = 0;
        for(int i = 0; i < n; i++) scanf("%d", a+i);
        std::sort(a, a + n);
        int pre = a[0];
        int cnt = 1;
        for(int i = 1; i < n; i++)
        {
            if(a[i] == pre) cnt++;
            else break;
        }
        if(cnt == n)
        {
            printf("-1\n");
            continue;
        }
        printf("%d %d\n", cnt, n - cnt);
        for(int i = 0; i < cnt; i++) printf("%d ", a[i]);
        printf("\n");
        for(int i = cnt; i < n; i++) printf("%d ", a[i]);
        printf("\n");
    }
    return 0;
}