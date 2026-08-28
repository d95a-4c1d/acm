#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    vector<int> a(n + 2), suf(n + 2), pre(n + 2);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        pre[i] = a[i - 1] < a[i] ? pre[i - 1] + 1 : 1;
    for (int i = n; 1 <= i; --i)
        suf[i] = a[i] < a[i + 1] ? suf[i + 1] + 1 : 1;
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans = max(ans, pre[i - 1] + 1);
        ans = max(ans, suf[i + 1] + 1);
        if (a[i - 1] + 1 < a[i + 1])
            ans = max(ans, pre[i - 1] + suf[i + 1] + 1);
    }
    cout << ans;
}