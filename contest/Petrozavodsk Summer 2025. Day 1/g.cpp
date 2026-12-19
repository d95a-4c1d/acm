#include <iostream>
#include <algorithm>
using namespace std;
using ll = long long;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        ll a1, a2, a3;
        cin >> a1 >> a2 >> a3;
        ll ans = 0;
        ans += a1 / 3, a1 %= 3;
        while (a1 != 0 && a2 >= 2)
            --a1, a2 -= 2, ++ans;
        while (a1 != 0 && a3 >= 2)
            --a1, a3 -= 2, ++ans;
        ans += (a2 + a3) / 3;
        cout << ans << '\n';
    }
}