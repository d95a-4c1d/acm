#include <cstdio>
#define int long long
signed main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);
    int cnt = 0;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            if((i*i + j*j) % m == 0) cnt++;
    printf("%lld", cnt);
    return 0;
}