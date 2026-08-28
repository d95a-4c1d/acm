#include <vector>
#include <iostream>
using namespace std;
using ll = long long;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int n, m, d;
    cin >> n >> m >> d;

    ll ssum = 0;
    vector<ll> sum(d);
    for (int i = 0 ; i < n; ++i)
    {
        for (int j = 0; j < d; ++j)
        {
            ll xj;
            cin >> xj;
            sum[j] += xj;
            ssum += xj * xj;
        }
    }

    for (int i = 0; i < m; ++i)
    {
        ll ans = ssum, qj;
        for (int j = 0; j < d; ++j)
            cin >> qj, ans += n * qj * qj - 2 * sum[j] * qj;
        cout << ans << '\n';
    }
}   