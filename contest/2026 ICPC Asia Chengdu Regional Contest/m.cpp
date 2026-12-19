#include <iostream>
using namespace std;

const int INF = 0x3f3f3f3f;

void solve(void)
{
    int n;
    cin >> n;

    int M = -INF, R = -INF, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        R = max(R, r);
        if (M < l)
        {
            ++cnt;
            M = R;
        }
    }
    cout << cnt << '\n';
}

int main(void)
{
    int T;
    cin >> T;
    while (T--)
        solve();
}