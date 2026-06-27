#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    vector<int> c(n + 1), w(n + 1), ans(n + 1);
    int prev = 1;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i], ans[i] = n + w[i];

    for (int i = 2; i <= n + 1; ++i)
    {
        if (i == n + 1 || c[i] != c[i - 1])
        {
            int l = prev, r = i - 1, col = c[i - 1], len = r - l + 1;
            if (l == 1 || r == n)
                ans[col] -= len;
            ans[col] = min(ans[col], ans[col] - len + w[col]);
            prev = i;
        }
    }

    for (int i = 1; i <= n; ++i)
        cout << ans[i] << ' '; 
}