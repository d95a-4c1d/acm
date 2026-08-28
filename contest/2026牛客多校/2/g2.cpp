#include <iostream>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;
#define gcd(x, y) __gcd((x), (y))

signed main(void)
{
    int n = 10000;
    for (int i = 2; i <= n; ++i)
    {
        for (int j = i + 1; j <= n; ++j)
        {
            if (gcd(i, j) == 1)
                continue;

            bool ok = 0;
            for (int k = i + 1; k < j; ++k)
            {
                if (gcd(i, k) == 1 && gcd(k, j) == 1)
                {
                    ok = 1;
                    break;
                }
            }

            if (!ok)
            {
                cout << i << ' ' << j << endl;
            }
        }
    }
}