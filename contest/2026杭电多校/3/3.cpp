#include <iostream>
#include <utility>
#include <algorithm>
#include <queue>
#include <cmath>
#include <cstring>
using namespace std;
using ll = long long;

const int MAXN = 1e5 + 5;
const ll INF = 0x3f3f3f3f3f3f3f3f;

ll f[64];

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        memset(f, INF, sizeof(ll) * 64);
        f[0] = 0;
        for (int i = 1; i <= n; ++i)
        {
            ll bi;
            cin >> bi;
            for (int j = 63; j >= 0; --j)
            {
                if (f[j] <= bi)
                {
                    f[j + 1] = min(f[j + 1], bi + f[j]);
                    break;
                }
            }
        }

        for (int j = 63; j >= 0; --j)
        {
            if (f[j] < INF)
            {
                cout << j << '\n';
                break;
            }
        }
    }
}