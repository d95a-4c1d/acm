#include <iostream>
#include <vector>
#include <numeric>
#include <utility>
#include <algorithm>
using namespace std;

template <typename T>
using V = vector<T>;
template <typename T1, typename T2>
using P = pair<T1, T2>;

#define all(x) x.begin(), x.end()

bool check(int mid, int m, const V<P<int, int>> &d)
{
    V<P<int, int>> ping, pong;
    for (auto [d1, d2] : d)
    {
        pong.clear();
        int a = mid / d1, b = (mid - a * d1) / d2;
        while (a >= 0)
        {
            pong.push_back({a, b});
            for (auto [c, d] : ping)
            {
                int x = min(m, a + c);
                int y = min(m, b + d);
                if (x == m && y == m)
                    return true;
                pong.push_back({x, y});
            }
            --a, b = (mid - a * d1) / d2;
        }
        sort(all(pong));
        ping.clear();
        int best = -1;
        for (auto it = pong.rbegin(); it != pong.rend(); ++it)
        {
            auto [x, y] = *it;
            if (y <= best)
                continue;
            ping.push_back({x, y});
            best = y;
        }
    }
    return false;
}

int main(void)
{
    int n, m;
    cin >> n >> m;
    V<P<int, int>> d(n);
    int lim = 1e9;
    for (auto &[d1, d2] : d)
    {
        cin >> d1 >> d2;
        lim = min(lim, (d1 + d2) * m);
    }
    int l = 1, r = lim;
    while (l < r)
    {
        int mid = midpoint(l, r);
        if (check(mid, m, d))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l << '\n';
}