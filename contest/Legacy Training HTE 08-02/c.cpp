#include <cstdio>
#include <vector>
#include <algorithm>
typedef long long ll;
bool isdigit(char c)
{
    return '0' <= c && c <= '9';
}
inline ll read()
{
    ll read_result = 0, is_below_0 = 0;
    char now_ch = 0;
    while (!isdigit(now_ch))
    {
        is_below_0 |= now_ch == '-';
        now_ch = getchar();
    }
    while (isdigit(now_ch))
    {
        read_result = (read_result << 3) + (read_result << 1) + (now_ch ^ 48);
        now_ch = getchar();
    }
    return is_below_0 ? -read_result : read_result;
}

const int MAXN = 2e5 + 114;
int a[MAXN];
ll c[MAXN];
int main(void)
{
    int n = read(), m = read();
    for (int i = 1; i <= n; i++) a[i] = read();
    std::sort(a + 1, a + n + 1);
    for(int i = 1; i <= n; i++) c[i] = c[i-1] + a[i];
    for(int i = 1; i <= m; i++)
    {
        ll ans = 0;
        int p = i;
        while(p > 0) ans += c[p], p -= m;
        printf("%lld ", ans);
    }
    return 0;
}