#include <iostream>
#include <vector>
#include <string>
using namespace std;
template <typename T>
using V = vector<T>;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        string ss;
        cin >> ss;
        string s = '\0' + ss;
        V<int> pre(s.size());
        bool flag = true;
        for (int i = 1; i <= n; ++i)
        {
            pre[i] = pre[i - 1] + s[i] - '0';
            // zero[i] = s[i] == '0' || zero[i - 1];
            if (s[i] < s[i - 1])
                flag = false;
        }
        if (flag)
        {
            cout << 0 << '\n';
            continue;
        }

        int ans = n - pre[n];
        if (s[1] == '1')
        {
            cout << ans << '\n';
            continue;
        }
        for (int k = 0; k <= n; ++k)
        {
            int cur = 0;
            // if (!zero[k])
            // continue;
            cur += pre[k] - pre[0];
            cur += n - k - (pre[n] - pre[k]);
            ans = min(ans, cur);
        }
        cout << ans << '\n';
    }
}