#include <iostream>
using namespace std;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        long long n, m, x, y;
        cin >> n >> m >> x >> y;
        if (n == 0 && m == 0)
        {
            cout << 0 << '\n';
            continue;
        }
        if (y == 0)
        {
            cout << x << '\n';
            continue;
        }
        long long k = (x + y - 1) / y - 1;
        if (x > y)
        {
            if (m == 0)
                cout << x + (n - 1) * y;
            else if (n > 0)
            {
                long long ans = x + (m ? n : n - 1) * y;
                if (n >= k)
                    ans = max(ans, x + (n - k + m) * y);
                cout << ans;
            }
            else
            {
                cout << x;
            }
        }
        else
        {
            cout << (n + m) * y;
        }
        cout << '\n';
    }
}