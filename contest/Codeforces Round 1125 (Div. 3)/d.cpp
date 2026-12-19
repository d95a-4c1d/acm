#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;
template <typename T>
using V = vector<T>;
using ll = long long;

const ll INF = 0x3f3f3f3f3f3f3f3f;

void solve(void)
{
    ll n, k;
    cin >> n >> k;
    V<ll> f(n + 1);
    V<ll> w(n + 1);
    ll lim = INF;
    for (int i = 1; i <= n; ++i)
    {
        ll a, b, c;
        cin >> a >> b >> c;
        w[i] = a + b + c;
        if (a <= b && a <= c && b <= c)
        {
            f[i] = INF;
            if (a < c)
                f[i] = min(f[i], b - a + 1);
            if (a < b)
                f[i] = min(f[i], min(c - a + 1, c - b + 1));
            if (f[i] == INF)
                lim = min(lim, w[i]);
            
        }
    }
    ll l = -INF, r = lim;
    while (l < r)
    {
        ll mid = midpoint(r, l);
        // cout << l << ' ' << r << ' ' << mid << '\n';
        ll used = 0;
        for (int i = 1; i <= n; ++i)
            if (w[i] < mid)
                used += mid - w[i] + 2 * f[i];
        if (used > k)
            r = mid - 1;
        else
            l = mid;
    }
    cout << l << '\n';
}

int main(void)
{
    int T;
    cin >> T;
    while (T--)
        solve();
}