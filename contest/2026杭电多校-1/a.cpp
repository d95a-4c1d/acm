#include <iostream>
using namespace std;
#define int long long
const int INF = 0x3f3f3f3f3f3f3f3f;

signed main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int T;
    cin >> T;
    while (T--)
    {
        int x, y, n, m, a[4], b[4];
        int &apmax = a[0] = 0;
        int &apmin = a[1] = 0;
        int &ammax = a[2] = 0;
        int &ammin = a[3] = 0;
        int &bpmax = b[0] = 0;
        int &bpmin = b[1] = 0;
        int &bmmax = b[2] = 0;
        int &bmmin = b[3] = 0;
        cin >> x >> y >> n >> m;
        for (int i = 1; i <= n; ++i)
        {
            int ai;
            cin >> ai;
            if (ai >= 0)
            {
                apmax = max(ai, apmax);
                apmin = min(ai, apmin);
            }
            else
            {
                ammax = max(ai, ammax);
                ammin = min(ai, ammin);
            }
        }
        for (int i = 1; i <= m; ++i)
        {
            int bi;
            cin >> bi;
            if (bi >= 0)
            {
                bpmax = max(bi, bpmax);
                bpmin = min(bi, bpmin);
            }
            else
            {
                bmmax = max(bi, bmmax);
                bmmin = min(bi, bmmin);
            }
        }
        int ans = -INF;
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                ans = max(ans, (x + a[i]) * (y + b[j]));
        cout << ans << '\n';
    }
}