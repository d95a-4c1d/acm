#include <cstdio>
#define int long long
signed main(void)
{
    int T;
    scanf("%lld", &T);
    while(T--)
    {
        int n;
        scanf("%lld", &n);
        int i;
        for(i = 1;;i++) if(n % i) break;
        
        printf("%lld\n", i - 1);
    }
    return 0;
}