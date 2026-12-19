#include <iostream>
#include <numeric>
#include <cmath>
using namespace std;

using ll = long long;

const ll INF = 0x3f3f3f3f3f3f3f3f;

ll best;

void upd(ll curr)
{
    best = min(best, curr);
}

ll star(ll a, ll b)
{
    return 2 * log2(a) + 2;
}

void f(ll a, ll b, ll curr)
{
    if (curr >= best)
        return;
    if (a == 0 && b == 0)
        return upd(curr);
    if (a == 0 || b == 0)
        return upd(curr + 1);
    upd(curr + star(a, b));
    ll d = gcd(a, b);
    a /= d, b /= d;
    f(a - 1, b, curr + 1);
    f(a, b - 1, curr + 1);
}

void solve()
{
    ll a, b;
    cin >> a >> b;
    best = INF;
    f(a, b, 0);
    cout << best << '\n';
}

int main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
        solve();
}