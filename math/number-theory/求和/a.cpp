#include <cstdio>
#include <cctype>
#define int long long
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define drep(i, r, l) for(int i = r, i##e = l; i >= i##e; --i)

namespace FR
{
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 1e5 + 5;
const int p = 10007;
int num[MAXN], col[MAXN];
int sum1[MAXN][2], sum2[MAXN][2], sum3[MAXN][2], sum4[MAXN][2];
int n, m, ans;
void add(int x)
{
    ans = (ans + x) % p;
}

int sumid(int i)
{
    return 1ll * (n + i + 2) * (n - i) / 4;
}

signed main(void)
{
    n = rd(), m = rd();
    rep(i, 1, n) num[i] = rd();
    rep(i, 1, n) col[i] = rd();
    drep(i, n, 1)
    {
        add(1ll * sum4[col[i]][i&1] * i * num[i]);
        add(1ll* i * sum1[col[i]][i&1]);
        add(1ll* num[i] * sum3[col[i]][i&1]);
        add(sum2[col[i]][i&1]);
        sum1[col[i]][i&1] += num[i];
        sum2[col[i]][i&1] += num[i] * i;
        sum3[col[i]][i&1] += i;
        sum4[col[i]][i&1] += 1;
    }
    return printf("%lld\n", ans), 0;
}