#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;
template <typename T>
using V = vector<int>;

#define all(x) x.begin(), x.end()

V<int> pri;
V<bool> vis;
const int MAXAI = 1e6 + 5;
const int P = 998244353;
void euler(void)
{
    pri.clear();
    vis.assign(MAXAI, false);
    for (int i = 2; i < MAXAI; ++i)
    {
        if (!vis[i])
            pri.push_back(i);
        for (int p : pri)
        {
            if (p * i >= MAXAI)
                break;
            vis[p * i] = true;
            if (i % p == 0)
                break;
        }
    }
}

V<int> gen(int x)
{
    int backup = x;
    V<int> ans;
    for (int p : pri)
    {
        if (p * p > backup)
            break;
        if (x % p == 0)
            ans.push_back(p);
        else
            continue;
        while (x % p == 0)
            x /= p;
    }
    if (x != 1)
        ans.push_back(x);
    return ans;
}

void solve(void)
{
    int n, N;
    cin >> n, N = n + 1;
    V<int> a(N), dis(N), cnt(N);
    cnt[0] = 1;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    map<int, int> last;
    for (int v = 1; v <= n; ++v)
    {
        V<int> pre = {0};
        for (int p : gen(a[v]))
            pre.push_back(last[p]), last[p] = v;
        sort(all(pre));
        pre.erase(unique(all(pre)), pre.end());;
        for (int u : pre)
            dis[v] = max(dis[v], dis[u] + 1);
        for (int u : pre)
            if (dis[u] + 1 == dis[v])
                cnt[v] = (cnt[v] + cnt[u]) % P;
    }
    int maxlen = 0;
    for (int v = 1; v <= n; ++v)
        maxlen = max(maxlen, dis[v]);
    cout << maxlen << '\n';
    int maxcnt = 0;
    for (int v = 1; v <= n; ++v)
        if (dis[v] == maxlen)
            maxcnt = (maxcnt + cnt[v]) % P;
    cout << maxcnt << '\n';
}

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    euler();
    int T = 1;
    // cin >> T;
    while (T--)
        solve();
}