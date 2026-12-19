#include <iostream>
using namespace std;
const int MAXN = 2e5 + 5;
bool vis[MAXN];

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    for (int i = 2; i < MAXN; ++i)
        if (!vis[i])
            for (int p = i * 2; p < MAXN; p += i)
                vis[p] = 1;
    while (T--)
    {
        int n;
        cin >> n;
        if (n == 2)
            cout << 1 << ' ' << 2;
        else if (n == 3 || n == 4)
            cout << -1;
        else if (vis[n - 1])
        {
            for (int i = 1; i <= n; ++i)
                cout << i << ' ';
        }
        else
        {
            for (int i = 1; i <= n - 4; ++i)
                cout << i << ' ';
            cout << n << ' '
                 << n - 1 << ' '
                 << n - 2 << ' '
                 << n - 3 << ' ';
        }
        cout << '\n';
    }
}