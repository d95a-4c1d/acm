#include <iostream>
#include <algorithm>
#define int long long
using namespace std;

const int MAXN = 1e5 + 5;
int a[MAXN], f[MAXN];

signed main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        a[0] = a[n + 1] = f[0] = f[n + 1] = 0;
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        for (int i = 1; i <= n + 1; ++i)
        {
            f[i] = f[i - 1] + min(a[i - 1], a[i]);
        }
        cout << f[n + 1] << '\n';
    }
}