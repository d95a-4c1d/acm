#include <queue>
#include <vector>
#include <utility>
#include <iostream>
#include <algorithm>
using namespace std;

int main(void)
{
    int n, m;
    cin >> m >> n;
    vector<pair<int, int>> g(n);
    for (auto &it : g)
        cin >> it.first;
    for (auto &it : g)
        cin >> it.second;
    sort(g.begin(), g.end());

    int ans = m;
    priority_queue<int> q;
    for (auto [t, w] : g)
        if (q.size() < t)
            q.push(-w);
        else if (-w < q.top())
            ans += q.top(),
            q.pop(), q.push(-w);
    cout << ans;
}