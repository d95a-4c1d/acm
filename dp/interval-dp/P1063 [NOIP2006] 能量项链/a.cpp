#include <iostream>
#include <algorithm>
using namespace std;

const int MAXN = 100 + 5;

#define TRANS(X, Y) (((Y) > (X)) && ((X) = (Y)))

int f[2 * MAXN][2 * MAXN];
int a[2 * MAXN];

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i + n] = a[i];
    }

    int ans = 0;
    for (int len = 2; len <= n; ++len)
    {
        for (int i = len; i <= 2 * n; ++i)
        {
            int l = i - len + 1, r = i;
            for (int k = l; k < r; ++k)
            {
                TRANS(f[l][r], f[l][k] + f[k + 1][r] + a[l] * a[k + 1] * a[r + 1]);
                TRANS(ans, f[l][r]);
            }
        }
    }

    cout << ans << endl;
    return 0;
}