#include <iostream>
using namespace std;

int main(void)
{
    cin.tie(0)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        long long ans = 0;
        for (int i = 1; i <= n; ++i)
        {
            int a;
            cin >> a;
            if (a != 1 || i == n)
                ans += a;
        }
        cout << ans << '\n';
    }
}