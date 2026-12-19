#include <iostream>
#include <vector>
using namespace std;

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int n;
    cin >> n;
    vector<pair<int, int>> a(n + 1, {0, -1});
    for (int i = 1; i <= n; ++i)
        cin >> a[i].first;
    int m;
    cin >> m;
    vector<int> suf(m + 1);
    for (int t = 0; t < m; ++t)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int x, y;
            cin >> x >> y;
            a[x] = {y, t};
        }
        else
        {
            int x;
            cin >> x;
            suf[t] = x;
        }
    }
    for (int t = m - 1; t >= 0; --t)
        suf[t] = max(suf[t], suf[t + 1]);
    for (int i = 1; i <= n; ++i)
    {
        auto [ai, t] = a[i];
        cout << max(ai, suf[t + 1]) << ' ';
    }
    cout << '\n';
}