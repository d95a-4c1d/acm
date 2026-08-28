#include <cmath>
#include <iostream>
#include <set>
#include <vector>
#define int long long
using namespace std;

const int INF = 0x3f3f3f3f3f3f3f3f;

int sign(int x)
{
    if (x < 0)
        return -1;
    if (x > 0)
        return 1;
    return 0;
}

signed main(void)
{
    int n;
    cin >> n;
    vector<int> a(n + 1), t(n + 1), d(n + 1);
    vector<vector<int>> e(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> t[i], e[t[i]].push_back(i);
    for (int i = 1; i <= n; ++i)
        cin >> a[i], a[i] *= 2; // 坐标放大两倍，速度放大两倍
    for (int i = 1; i <= n; ++i)
        d[i] = sign(a[t[i]] - a[i]);

    set<pair<int, int>> q;
    vector<pair<int, int>> r(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] == d[t[i]])
            q.insert(r[i] = make_pair(INF, i)).first;
        else
            q.insert(r[i] = make_pair(abs(a[i] - a[t[i]]) / 2, i)).first;
    }

    int curr = 0;
    auto pos = [&](int i, int t) {
        return a[i] + d[i] * t;
    };
    vector<int> ans(n + 1);
    vector<bool> dead(n + 1);
    while (!q.empty())
    {
        auto [tao, idx] = *q.begin();
        curr = tao, q.erase(r[idx]);
        ans[idx] = curr, dead[idx] = true;

        for (int jdx : e[idx])
        {
            if (dead[jdx])
                continue;
            int new_tao = curr + abs(pos(jdx, curr) - pos(idx, curr));
            q.erase(r[jdx]);
            q.insert(r[jdx] = make_pair(new_tao, jdx));
        }
    }

    for (int i = 1; i <= n; ++i)
        cout << ans[i] << ' ';
}