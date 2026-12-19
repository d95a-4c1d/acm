#include <vector>
#include <iostream>
using namespace std;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        int n, pre = 0, ans = 0;
        cin >> n;
        for (int i = 0; i < n; ++i)
        {
            int a;
            cin >> a;
            if (a >= pre)
                pre = a;
            else
                ++ans;
        }
        cout << ans << '\n';
    }
}