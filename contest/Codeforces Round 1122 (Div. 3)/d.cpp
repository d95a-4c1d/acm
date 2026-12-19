#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
template <typename T>
using V = vector<T>;
#define all(x) x.begin(), x.end()
#define sz(x) (int)x.size()

void solve(void)
{
    int n;
    cin >> n;
    V<int> b(n);
    for (int i = 1; i <= n; ++i)
    {
        int ai;
        cin >> ai;
        b[i - 1] = ai - i;
    }
    sort(all(b));
    b.erase(unique(all(b)), b.end());
    int ans = 1, cur = 1;
    for (int i = 1; i < sz(b); ++i)
    {
        if (b[i] == b[i - 1] + 1)
            ++cur;
        else
            cur = 1;
        ans = max(ans, cur);
    }
    cout << ans << '\n';
}

int main(void)
{
    int T;
    cin >> T;
    while (T--)
        solve();
}