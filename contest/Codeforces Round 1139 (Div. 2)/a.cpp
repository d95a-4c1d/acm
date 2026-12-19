#include <iostream>
#include <string>
using namespace std;

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        string s;
        cin >> s;
        char be = s[0];
        int ans = 0;
        for (; ans < n; ++ans)
            if (s[ans] != be)
                break;
        cout << ans << '\n';
    }
}