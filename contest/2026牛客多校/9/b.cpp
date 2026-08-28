#include <iostream>
#include <vector>
#include <climits>
using namespace std;


int main(void)
{
    int n, m;
    cin >> n >> m;
    vector<int> rowcnt(n + 1);
    vector<int> colcnt(n + 1);
    for (int i = 0; i < m; ++i)
    {
        int x, y;
        cin >> x >> y;
        ++rowcnt[x];
        ++colcnt[y];
    }
    int ans = INT_MAX;
    for (int i = 1; i <= n; ++i)
    {
        ans = min(ans, n - rowcnt[i]);
        ans = min(ans, n - colcnt[i]);
    }
    cout << ans;
}