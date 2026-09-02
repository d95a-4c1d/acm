#include <cstdio>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define int long long
using namespace std;
const int MAXP = 1e3 + 5;
const int mod = 1e9 + 7;

int f[MAXP][MAXP], ci[MAXP], cj[MAXP];

signed main(void)
{
    int n, m, p, ans = 0;
    scanf("%lld%lld%lld", &n, &m, &p);
    rep(i, 0, p - 1) rep(j, 0, p - 1) f[i][j] = i * j % p;
    rep(i, 0, p - 1) ci[i] = ((n + p - i) / p - (p - i) / p) % mod, cj[i] = ((m + p - i) / p - (p - i) / p) % mod;
    rep(i, 0, p - 1) rep(j, 0, p - 1) ans = (ans + ci[i] * cj[j] % mod * f[i][j] % mod) % mod;
    return printf("%lld\n", ans), 0;
}