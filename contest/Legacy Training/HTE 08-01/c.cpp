#include <cstdio>
#define int long long
signed main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        int n;
        scanf("%d", &n);
        int ans = n*(n+1)/2;
        int i = 2;
        for(; i*i <= 2*n - 1; i++);
        i--;
        int a = (i*i)/2;
        int b = i*i - n;
        if(b < 1) b = 1;
        ans -= (a - b + 1)*(a+b) / 2;
        printf("%lld\n", ans);
    }
    return 0;
}