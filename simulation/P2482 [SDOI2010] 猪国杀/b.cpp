#include <cstdio>
#include <vector>
#include <string.h>
using namespace std;
#define int long long

const int P = 1e9 + 7;

signed main(void)
{
    int n;
    scanf("%lld", &n);
    vector<int> a(n + 1), s(n + 1), ss(n + 1), sss(n + 1);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]),
        s[i] = (s[i - 1] + a[i]) % P,
        ss[i] = (ss[i - 1] + s[i] * a[i]) % P,
        sss[i] = (sss[i - 1] + a[i] * ss[i]) % P;

    int ans = ((((s[n] * s[n]) % P * s[n]) % P
        - (2 * s[n] * ss[n]) % P) % P
        + sss[n] % P) % P * 6 % P;

    if (ans < 0)
        ans = (ans + P) % P; 
    
    return printf("%lld\n", ans), 0;
}