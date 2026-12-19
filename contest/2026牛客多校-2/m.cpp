#include <iostream>
using namespace std;
#define int long long

signed main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n, m;
        cin >> n >> m;
        if (n >= m + 1)
        {
            cout << (m + 1) * m / 2 - m << '\n';
        }
        else
        {
            cout << n * (n - 1) / 2 - m << '\n';
        }
    }
}