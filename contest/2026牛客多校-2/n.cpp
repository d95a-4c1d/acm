#include <iostream>
#include <algorithm>
#define int long long
using namespace std;

const int MAXN = 2e5 + 5;
const int INF = 0x3f3f3f3f3f3f3f3f;
int a[MAXN], s[MAXN];

signed main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n, k;
        cin >> n >> k;
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        sort(a + 1, a + 1 + n);

        // for (int i = 1; i <= n; ++i)
        // {
        //     cout << a[i] << ' ';
        // }
        // cout << '\n';

        for (int i = 1; i <= n; ++i)
            s[i] = s[i - 1] + a[i];

        if (k <= 2)
        {
            cout << s[n] << '\n';
            continue;
        }

        int be = (k - 1) / 2 + 1, len = k - (k - 1) / 2, ans = -INF;
        for (int i = be; i + len - 1 <= n; ++i)
        {
            int l = i, r = l + len - 1;
            int curr = s[n] - s[be - 1] - (s[r] - s[l - 1]);
            if (k % 2 == 0)
            {
                curr += k * (a[l] + a[l + 1]) / 2;
            }
            else
            {
                curr += k * a[l];
            }
            if (curr > ans)
            {
                ans = curr;
                // cout << l << ' ' << r << '\n';
            }
        }
        cout << ans << '\n';
    }
}