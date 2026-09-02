#include <iostream>
using namespace std;
#define rep(i, l, r) for(int i = l, i##end = r; i <= i##end; ++i)
#define a(i, j) a[i][j]
#define f(i, j) f[i][j]
#define g(i, j) g[i][j]
#define s(i) s[i]
#define int long long
typedef int num;

const int p = 998244353;
const int MAXN = 105;
const int MAXM = 2005;

int a[MAXN][MAXM], f[MAXN][MAXM], g[MAXN][MAXM], s[MAXN];

signed main(void)
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int n, m;
    cin >> n >> m;
    rep(i, 1, n) rep(j, 1, m)
        cin >> a(i, j);
    rep(i, 1, n) rep(j, 1, m)
        s(i) = (s(i) + a(i, j)) % p;
    g(0, 0) = 1;
    rep(i, 1, n) rep(j, 0, n)
        g(i, j) = (g(i - 1, j) +
            1ll * s(i) * g(i - 1, j - 1) % p) % p;
    
    int ans = 0;
    rep(col, 1, m)
    {
        f(0, n) = 1;
        rep(i, 1, n) rep(j, n - i, n + i)
            f(i, j) = (f(i - 1, j) +
                1ll * a(i, col) * f(i - 1, j - 1) % p +
                1ll * (s[i] - a(i, col)) * f(i - 1, j + 1) % p) % p;
        rep(j, n + 1, 2 * n) ans = (ans - f(n, j) + p) % p;
    }
    rep(j, 1, n) ans = (ans + g(n, j)) % p;
    
    return cout << ans << endl, 0;
}