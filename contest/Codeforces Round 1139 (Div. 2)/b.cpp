#include <iostream>
using namespace std;

using ll = long long;

void solve(void)
{
    int x, k;
    cin >> x >> k;
    ll L = 3 * (k / 2) + k % 2;
    ll R = 5 * (k / 2) + 3 * (k % 2);
    if (L <= x && x <= R)
        cout << "YES" << '\n';
    else
        cout << "NO" << '\n';
}

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
        solve();
}