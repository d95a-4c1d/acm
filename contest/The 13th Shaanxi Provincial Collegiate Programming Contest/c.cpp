#include <iostream>
#include <algorithm>
using namespace std;

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
    {
        long long a, b;
        cin >> a >> b;
        long long ans = b;
        while (__gcd(ans, a) != 1)
            ans = ans / __gcd(ans, a);
        if (__gcd(ans, b) > 1)
            cout << ans << '\n';
        else
            cout << -1 << '\n';
    }
}