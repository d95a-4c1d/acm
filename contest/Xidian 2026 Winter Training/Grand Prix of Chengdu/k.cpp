#include <cmath>
#include <cstring>
#include <vector>
#include <algorithm>
#include <iostream>
#define int long long
using std::vector;
using std::max;
using std::min;
using std::cin;
using std::cout;

const int MAXN = 2e5;
const int SIZE = 4 * MAXN + 114;
const int LGSZ = 20;

int s[SIZE],
    sp[SIZE],
    sz[SIZE],
    sn[SIZE],
    f[LGSZ][SIZE],
    g[LGSZ][SIZE],
    h[LGSZ][SIZE],
    t[LGSZ][SIZE];

int stmax(int a[][SIZE], int N, int L, int l, int r)
{
    if (r < l)
        return 0;

    int k = log(r - l + 1);
    int len = 1 << k;
    int ql = l, qr = r - len + 1;
    return max(a[k][ql], a[k][qr]);
}

signed main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n, L, k;
        cin >> n >> L >> k;

        const int N = (n + 5) * 4;

        memset(s, 0, sizeof(int) * (N + 114));

        vector<int> re(n + 1);
        for (int i = 1, l; i <= n; ++i)
            cin >> l, l += n + 1, re[i] = l, ++s[l], --s[l + L];
        for (int i = 1; i <= N; ++i)
        {
            s[i] += s[i - 1];
            sn[i] = s[i] == k - 1;
            sz[i] = s[i] == k;
            sp[i] = s[i] == k + 1;
        }
        for (int i = 1; i <= N; ++i)
        {
            sn[i] += sn[i - 1];
            sz[i] += sz[i - 1];
            sp[i] += sp[i - 1];
        }
        for (int a = 1, b; b = a + L - 1, b <= N; ++a)
        {
            f[0][a] = sp[a - 1] - sz[a - 1] + sn[b] - sz[b];
            g[0][a] = sz[a - 1] - sn[a - 1] + sz[b] - sp[b];
            h[0][a] = sz[a - 1] + sn[b] - sn[a - 1] - sz[b];
            t[0][a] = sz[a - 1] + sn[b] - sn[a - 1] - sz[b];
        }

        for (int k = 1; k < LGSZ; ++k)
        {
            memcpy(f[k], f[k - 1], sizeof(int) * (N + 114));
            memcpy(g[k], g[k - 1], sizeof(int) * (N + 114));
            memcpy(h[k], h[k - 1], sizeof(int) * (N + 114));
            memcpy(t[k], t[k - 1], sizeof(int) * (N + 114));
            for (int i = 0; i <= N; ++i)
            {
                int r = i + (1 << (k - 1));
                if (r <= N)
                {
                    if (f[k - 1][r] > f[k - 1][i])
                        f[k][i] = f[k - 1][r];
                    if (g[k - 1][r] > g[k - 1][i])
                        g[k][i] = g[k - 1][r];
                    if (h[k - 1][r] > h[k - 1][i])
                        h[k][i] = h[k - 1][r];
                    if (t[k - 1][r] > t[k - 1][i])
                        t[k][i] = t[k - 1][r];
                }
            }
        }

        int ans = sz[N];
        for (int i = 1; i <= n; ++i)
        {
            int l = re[i], r = l + L - 1;

            ans = max(ans, stmax(f, N, L, l + 1, r) + sz[l - 1] - sp[l - 1] + sz[r] - sn[r] + sz[N]);
            ans = max(ans, stmax(g, N, L, l - L + 1, l - 1) + sn[l - 1] - sz[l - 1] + sp[r] + sz[N] - sz[r]);
            ans = max(ans, stmax(h, N, L, 1, l - L) + sz[l - 1] + sp[r] - sp[l - 1] + sz[N] - sz[r]);
            ans = max(ans, stmax(t, N, L, r + 1, N - L + 1) + sz[l - 1] + sp[r] - sp[l - 1] - sz[r] + sz[N]);
        }

        cout << ans << '\n';
    }
}