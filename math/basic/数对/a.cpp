#include <cstdio>
#include <cctype>
#include <functional>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 5e5 + 5;
int bac[MAXN], a[MAXN];
int main(void)
{
    int n = rd();
    long long ans = 0;
    int maxx = 0;
    rep(i, 1, n) a[i] = rd();
    rep(i, 1, n) ++bac[a[i]], maxx = std::max(maxx, a[i]);
    rep(i, 1, n) for(int k = 1; k * a[i] <= maxx; ++k) ans += bac[k * a[i]];
    ans -= n;
    return printf("%lld\n", ans), 0;
}