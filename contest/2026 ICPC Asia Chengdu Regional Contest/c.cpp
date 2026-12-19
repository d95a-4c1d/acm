#include <iostream>
#include <cstring>
using namespace std;

using ll = long long;

const int MAXSUM = 5005;
const int MAXN = 105;
const int P = 998244353;

struct Int
{
    int x;
    Int() = default;
    Int(int a) : x(a % P) {}
    friend const Int operator+(const Int &lhs, const Int &rhs) { return Int{(lhs.x + rhs.x) % P}; }
    friend const Int operator-(const Int &lhs, const Int &rhs) { return Int{(lhs.x - rhs.x) % P}; }
    friend const Int operator*(const Int &lhs, const Int &rhs) { return Int{(int)(((ll)lhs.x * rhs.x) % P)}; }
    Int &operator+=(const Int &rhs) { return *this = *this + rhs; }
    Int &operator-=(const Int &rhs) { return *this = *this - rhs; }
    Int &operator*=(const Int &rhs) { return *this = *this * rhs; }
};


Int f[MAXN][MAXN][MAXSUM];

void init(void)
{
    const int N = 100, SUM = 5000;
    f[0][0][0] = 1;
    for (int len = 1; len <= N; ++len)
        for (int cnt = 0; cnt <= len; ++cnt)
        {
            memcpy(f[len][cnt], f[len - 1][cnt], MAXSUM * sizeof(Int));
            if (cnt - 1 >= 0)
                for (int sum = SUM; sum - len >= 0; --sum)
                    f[len][cnt][sum] += f[len - 1][cnt - 1][sum - len];
        }
}

Int qpow2(int k)
{
    Int x = 1, tmp = 2;
    while (k)
    {
        if (k & 1)
            x *= tmp;
        k >>= 1, tmp *= tmp;
    }
    return x;
}

Int dp[MAXN][MAXN];
int v[MAXN], p[MAXN];
void solve(void)
{
    memset(dp, 0, sizeof(dp));
    memset(v, 0, sizeof(v));
    memset(p, 0, sizeof(p));
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> p[i] >> v[i];
    p[0] = 1, v[0] = 0;
    dp[0][0] = 1;
    for (int i = 1; i <= m; ++i)
    {
        int len = p[i] - p[i - 1];
        int sum = v[i] - v[i - 1];
        for (int cnt = 0; cnt <= p[i]; ++cnt)
            for (int k = max(0, cnt - len); k <= cnt; ++k)
                dp[i][cnt] += dp[i - 1][k] * f[len][cnt - k][sum - k * len];
    }
    Int ans = 0;
    for (int cnt = 0; cnt <= n; ++cnt)
        ans += dp[m][cnt];
    ans *= qpow2(n - p[m]);
    cout << ans.x << '\n';
}

int main(void)
{
    init();
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
        solve();
}