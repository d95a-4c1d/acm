#include <cstdio>
typedef long long ll;

const int MAXN = 2e5 + 114;
int n;
ll a[MAXN];

ll ans = 0;

ll getans(int i)
{
    if(a[i] < a[i-1]) return (a[i-1] - a[i]) * a[i];
    else if(a[i] > a[i-1]) return (a[i] - a[i-1]) * (n - a[i] + 1);
    else return 0;
}

void genans(void)
{
    ans += a[1] * (n - a[1] + 1);
    for(int i = 2; i <= n; i++) ans += getans(i);
}

void updateans(int i, int k)
{
    ans -= getans(i);
    if(i < n) ans -= getans(i+1);
    a[i] = k;
    ans += getans(i);
    if(i < n) ans += getans(i+1);
}

int main(void)
{
    scanf("%d", &n);
    for(int i = 1; i <= n; i++) scanf("%d", &a[i]);
    genans();
    int q;
    scanf("%d", &q);
    while(q--)
    {
        int x, k;
        scanf("%d%d", &x, &k);
        updateans(x, k);
        printf("%lld\n", ans);
    }
    return 0;
}