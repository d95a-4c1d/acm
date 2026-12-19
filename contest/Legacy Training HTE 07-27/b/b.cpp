#include <cstdio>
#include <algorithm>
typedef long long ll;
const int MAXN = 2e5 + 114;
const int p = 1e9+7;
int a[MAXN], b[MAXN];
int main(void)
{
    int n; scanf("%d", &n);
    for(int i = 0; i < n; i++) scanf("%d", &a[i]);
    for(int i = 0; i < n; i++) scanf("%d", &b[i]);
    std::sort(a, a+n);
    std::sort(b, b+n);

    int j = 0;
    ll ans = 1;
    b[n] = 1e9+7;
    for(int i = 0; i < n; i++)
    {
        while(b[j] < a[i]) j++;
        ans = ((j - i) * ans) % p;
    }
    printf("%d", ans);
    return 0;
}