#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

const long long INF = 0x3f3f3f3f3f3f3f3f;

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
        vector<int> a(n + 1);
        vector<long long> s(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        sort(a.begin(), a.end());
        for (int i = 1; i <= n; ++i)
            s[i] = a[i] + s[i - 1];
        
        vector<pair<long long, long long>> sol(n + 1);
        for (int i = 1; i <= n; ++i)
        {
            int l = 1, r = i - 1;
            while (l < r)
            {
                int mid = (l + r + 1) / 2;
                if (s[i - 1] - s[mid - 1] > a[i])
                    l = mid;
                else
                    r = mid - 1;
            }
            if (s[i - 1] - s[l - 1] > a[i])
                sol[i] = make_pair(i - l + 1, i);
            else
                sol[i] = make_pair(n + 1, i);
        }

        sort(sol.begin() + 1, sol.end());

        vector<long long> ans(n + 1, 0);
        for (int i = 1; i <= n; ++i)
        {
            auto [len, idx] = sol[i];
            if (len <= n)
                ans[len] = max(ans[len], s[idx] - s[idx - len - 1]);
        }

        for (int k = 1; k <= n; ++k)
        {
            cout << ans[k] << ' ';
        }
        cout << '\n';
    }
}