#include <iostream>
#include <map>
#include <vector>
#include <utility>
#include <algorithm>
#include <climits>

int main(void)
{
    using std::cin, std::cout;
    cin.tie(nullptr)->sync_with_stdio(false);

    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        std::vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        std::vector<bool> f(n + 1), g(n + 1);
        int ddl = INT_MIN, ans = 0;
        for (int i = 1; i <= n; ++i)
        {
            int cur = i - a[i];
            if (cur < ddl)
                goto fail;
            if (cur > ddl)
                f[i] = true, ddl = cur;
        }


        ddl = INT_MAX;
        for (int i = n; i >= 1; --i)
        {
            int cur = i + a[i];
            if (cur > ddl)
                goto fail;
            if (cur < ddl)
                g[i] = true, ddl = cur;
        }

        for (int i = 1; i <= n; ++i)
        {
            ans += f[i] && g[i];
            // cout << f[i] << ' ';
        }
        // cout << '\n';
        cout << ans << '\n';
        continue;
        fail: cout << "-1\n";
    }
}