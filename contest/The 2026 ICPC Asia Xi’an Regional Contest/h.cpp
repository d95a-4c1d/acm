#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;
#define int long long
#define all(x) x.begin(), x.end()

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

void solve(void)
{
    int n, x, y;
    cin >> n >> x >> y;
    int N = n + 1, flow = 0, pre = 0;
    V<int> a(N), b(N);
    for (int i = 1; i <= n; ++i)
        cin >> a[i], cin >> b[i];
    int pre_flow = 0, curr = 0;
    V<P<int, int>> events;
    for (int i = 1; i <= n; ++i)
    {
        int past = a[i] - a[i - 1];
        pre_flow = max(0ll, pre_flow - past);
        int now_flow = max(pre_flow, b[i]);
        curr += (now_flow - pre_flow) * y;
        events.push_back({pre_flow, +1});
        events.push_back({now_flow, -1});
        pre_flow = now_flow;
    }
    int ans = curr;
    sort(all(events));
    int pre_time = 0, segment_cnt = 0;
    for (auto [time, delta] : events)
    {
        int during = time - pre_time;
        curr += during * x;
        curr -= during * segment_cnt * y;
        ans = min(ans, curr);
        segment_cnt += delta;
        pre_time = time;
    }
    cout << ans << '\n';
}

signed main(void)
{
    int T;
    cin >> T;
    while (T--)
        solve();
}