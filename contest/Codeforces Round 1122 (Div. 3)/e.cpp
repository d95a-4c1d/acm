#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
template <typename T>
using V = vector<T>;
#define int long long
#define all(x) x.begin(), x.end()
#define sz(x) (int)x.size()
const int INF= 0x3f3f3f3f;
const int MAXN = 2e5 + 5;

V<int> pri;
int minp[MAXN];

void eular(void)
{
    const int N = 2e5;
    for (int i = 2; i <= N; ++i)
    {
        if (!minp[i])
            pri.push_back(i), minp[i] = i;
        for (int p : pri)
        {
            if (p * i > N)
                break;
            minp[p * i] = p;
            if (i % p == 0)
                break;
        }
    }
}

void solve(void)
{
    int n, k;
    cin >> n >> k;
    
    V<int> f(n + 1, INF);
    f[0] = f[1] = 0;
    for (int x = 2; x <= n; ++x)
    {
        if (x <= k)
        {
            f[x] = 0;
            continue;
        }

        int d = x;
        while (d != 1)
        {
            int p = minp[d];
            f[x] = min(f[x], p * f[x / p] + 1);
            while (d % p == 0)
                d /= p;
        }
    }

    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int ai;
        cin >> ai;
        ans += f[ai];
    }
    cout << ans << '\n';
}

signed main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    eular();
    int T;
    cin >> T;
    while (T--)
        solve();
}