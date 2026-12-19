#include <iostream>
#include <vector>
using namespace std;

#define int long long 

template <typename T>
using V = vector<T>;

const int INF = 0x3f3f3f3f3f3f3f3f;

void solve(void)
{
    int n, m, x, y, z;
    cin >> n >> m >> x >> y >> z;
    int N = n + 1, M = m + 1;
    V<int> a(N), b(M);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> b[i];
    if (m == 0)
    {
        cout << 0 << '\n';
        return;
    }
    V<int> pref(N), suff(N), f(N);
    for (int j = 1; j <= n; ++j)
        f[j] = x + (j - 1) * z + abs(a[j] - b[1]) * y;
    for (int i = 2; i <= m; ++i)
    {
        pref[0] = INF, pref[1] = f[1] - 1 * z, suff[n] = f[n] - n * z;
        for (int j = 2; j <= n; ++j)
            pref[j] = min(pref[j - 1], f[j] - j * z);
        for (int j = n - 1; j >= 1; --j)
            suff[j] = min(suff[j + 1], f[j] - j * z);
        f.assign(N, INF);
        for (int j = 1; j <= n; ++j)
        {
            f[j] = min(f[j], pref[j - 1] + (j - 1) * z);
            f[j] = min(f[j], suff[j] + n * z + (j - 1) * z + x);
            f[j] += abs(a[j] - b[i]) * y;
        }
    }
    int ans = INF;
    for (int j = 1; j <= n; ++j)
        ans = min(ans, f[j] + (n - j) * z);
    cout << ans << '\n';
}

signed main(void)
{
    int T;
    cin >> T;
    while (T--)
        solve();
}
