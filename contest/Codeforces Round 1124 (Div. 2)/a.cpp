#include <iostream>
using namespace std;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        using ll = long long;

        ll n, k;
        cin >> n >> k;
        ll ans1 = 2 * (k - 1);
        ll ans2 = 1 << (n - k + 1);
        cout << ans1 + ans2 << '\n';
    }
}