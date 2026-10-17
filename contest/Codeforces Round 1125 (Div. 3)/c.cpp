#include <iostream>
#include <queue>
#include <vector>
#include <cstring>
#include <map>
using namespace std;

const int BAC_SIZE = 6e4 + 10;
const int MAXN = 2e5 + 5;

map<int, int> bac1, bac2;
int a[MAXN];
int n, t, T;

void solve(void)
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    bac1.clear(), bac2.clear();
    queue<int> q;
    long long ans1 = 0, ans2 = 0;
    for (int i = 1; i + 4 <= n; i += 2)
    {
        if (q.size() == 3)
            bac1[q.front()] += 1, q.pop();
        int sum = a[i] + a[i + 2] - a[i + 4];
        q.push(sum);
        ans1 += bac1[sum];
        bac2[sum] += 1;
    }
    while (!q.empty())
        q.pop();
    bac1.clear();
    for (int i = 2; i + 4 <= n; i += 2)
    {
        if (q.size() == 3)
            bac1[q.front()] += 1, q.pop();
        int sum = a[i] + a[i + 2] - a[i + 4];
        q.push(sum);
        ans1 += bac1[sum];
        ans2 += bac2[sum];
    }
    // cout << ans1 << ' ' << ans2 << ' ';
    cout << ans1 + ans2 << '\n';
}

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> T;
    for (t = 1; t <= T; ++t)
        solve();
}