#include <cmath>
#include <cstdio>
#include <cctype>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0, sig = 1;
        char ch = gc();
        while(!isdigit(ch) && ch != '-') ch = gc();
        if(ch == '-') sig = -1, gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x * sig;
    }
} using FR::rd;
const int MAXN = 1e5 + 5;
int a[MAXN], al[MAXN], ar[MAXN], *lp = al + 1, *rp = ar + 1;
int main(void)
{
    int n = rd();
    rep(i, 1, n) a[i] = rd();
    std::sort(a + 1, a + n + 1, [](int a, int b){return abs(a) < abs(b);});
    rep(i, 1, n) (i & 1 ? *lp++ : *rp++) = a[i];
    std::reverse(ar + 1, rp);
    int *p = std::copy(al + 1, lp, a + 1);
    std::copy(ar + 1, rp, p);
    long long ans = 0;
    rep(i, 1, n)
    {
        ans += -2ll * a[i] * a[i%n+1];
        ans += 1ll * a[i] * a[i] + a[i%n+1] * a[i%n+1];
        // printf("%d\n", a[i]);
    }
    return printf("%lld\n", ans), 0;
}