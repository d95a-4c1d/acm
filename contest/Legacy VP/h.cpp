#include <iostream>
using namespace std;
#define int long long

signed main(void)
{
    cin.tie(0)->sync_with_stdio(0);
    int T;
    cin >> T;
    while (T--)
    {
        int x, y, X, Y;
        cin >> x >> y >> X >> Y;
        int dx = abs(X - x), dy = abs(Y - y);
        int cx = (dx + 1) / 2, cy = (dy + 1) / 2;
        if (dx == 0 && dy == 0)
        {
            cout << 0 << '\n';
            continue;
        }
        if (dx == 0) cx = 2;
        if (dy == 0) cy = 2;
        cout << max(cx, cy) << '\n';
    }
}