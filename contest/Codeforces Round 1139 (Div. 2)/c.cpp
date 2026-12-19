#include <iostream>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
using namespace std;

template <typename T>
using V = vector<T>;

using ll = long long;

void dbg_st(const multiset<ll> &st)
{
    cout << "----- dbg_st -----\n";
    for (const ll &sum : st)
        cout << sum << ' ';
    cout << "\n\n";
}

void solve(void)
{
    int n;
    cin >> n;
    V<int> a(n + 1);
    V<ll> sum(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        sum[i] = sum[i - 1] + a[i];
    ll ans = 0;
    map<int, ll> cnt;
    for (int i = n; i >= 1; --i)
    {
        const ll A = sum[i];
        const ll S = sum[n];
        if (A + 1 == 0)
            ans += max(n - 1 - i, 0) * (A * (S + 1) == 0);
        else if ((A * (S + 1)) % (A + 1) == 0)
        {
            const ll sumj = (A * (S + 1)) / (A + 1);
            ans += cnt[sumj];
        }
        if (i != n)
            ++cnt[A];
    }
    cout << ans << '\n';
}

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
        solve();
}