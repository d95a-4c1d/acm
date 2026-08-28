#include <cstdio>

int a[21];
int main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        int n;
        scanf("%d", &n);
        for(int i = 1; i <= n; i++) scanf("%d", &a[i]);
        int absmax = 0, pos = -1;
        for(int i = 1; i <= n; i++) if(a[i] > absmax || -a[i] > absmax) absmax = a[i], pos = i;

    }
}