#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;
using ll = long long;
const int P = 998244353;

bool flag[1024 * 10];
int dp[1024 * 10];

void solve(void)
{
    int n, m;
    cin >> n >> m;
    memset(flag, 0, sizeof(bool) * 2 * n + 5);
    memset(dp, 0, sizeof(int) * 2 * n + 5);

    bool fail = false;
    for (int i = 1; i <= m; ++i)
    {
        int a;
        cin >> a;
        if (a > 2 * n)
        {
           fail = true;
           continue;
        }
        flag[a] = 1;
    }
    if (fail)
        return cout << 0 << '\n', void();

    dp[0] = 1;
    // int ans = 0;
    for (int i = 1; i <= 2 * n; ++i)
        for (int j = i / 2; j >= 1; --j)
            if (!flag[i])
                dp[j] = (dp[j - 1] + dp[j]) % P;

    cout << dp[n] << '\n';
}

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
        solve();
}