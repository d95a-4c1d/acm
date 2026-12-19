#include <iostream>
#include <algorithm>
using namespace std;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n, m, cnt = 0, cnt0 = 0;
        cin >> n >> m;
        for (int i = 0, a; i < n; ++i)
            cin >> a, cnt += a > 0, cnt0 += a == 0;
        
        if (m == cnt)
            cout << 0 << '\n';
        else if (cnt < m)
            cout << (n - cnt - cnt0 > 1 && n - cnt0 - 1 >= m ? m - cnt : -1) << '\n';
        else
            cout << (n - cnt > 0 ? cnt - m : -1) << '\n';
    }
}