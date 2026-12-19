#include <iostream>
using namespace std;
using ll = long long;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        ll a, b, c;
        cin >> a >> b >> c;
        if (a >= b)
        {
            cout << a + c - b << '\n';
            continue;
        }

        ll ans1 = abs(a - b);
        ll ans2 = abs(a + c - b);
        cout << max(ans1, ans2) << '\n';
    }
}