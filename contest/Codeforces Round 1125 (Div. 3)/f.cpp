#include <iostream>
#include <vector>
#include <set>
#include <cassert>
#include <map>
using namespace std;
template <typename T>
using V = vector<T>;
using ll = long long;

#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
// #define SMOKE

V<int> xor_merge(const V<int> &a, const V<int> &b)
{
    V<int> ans;
    int l = 0, r = 0;
    while (l < sz(a) && r < sz(b))
    {
        if (a[l] < b[r])
            ans.push_back(a[l++]);
        else if (a[l] > b[r])
            ans.push_back(b[r++]);
        else
            ++l, ++r;
    }
    while (l < sz(a))
        ans.push_back(a[l++]);
    while (r < sz(b))
        ans.push_back(b[r++]);
    return ans;
}

const int MAXAI = 1e6 + 5;
V<int> pri;
V<bool> vis;
void init_prime(void)
{
    vis.resize(MAXAI);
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

V<int> generate(int x)
{
    V<int> ans;
    int backup = x;
    for (int p : pri)
    {
        if (x == 1)
            break;
        int cnt = 0;
        while (x % p == 0)
            ++cnt, x /= p;
        if (cnt & 1)
            ans.push_back(p);
        if (1ll * p * p >= backup)
        {
            if (x != 1)
                ans.push_back(x);
            break;
        }
    }
    return ans;
}

void solve(void)
{
    int n;
    cin >> n;
    V<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    map<V<int>, ll> single_set;
    for (int i = 1; i <= n; ++i)
        ++single_set[generate(a[i])];

    ll ans = 0;
    set<int> pre_sum;
    for (int i = 1; i <= n; ++i)
    {
        auto curr = generate(a[i]);
        for (int p : curr)
            if (pre_sum.contains(p))
                pre_sum.erase(p);
            else
                pre_sum.insert(p);
        if (pre_sum.size() <= 7)
            ans += single_set[V<int>(all(pre_sum))];
    }
    cout << ans << '\n';
}

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    init_prime();
#ifdef SMOKE
    V<int> a = {2, 3, 5, 7};
    V<int> b = {3, 5, 7};
    V<int> c = xor_merge(a, b);
    for (int i = 0; i < sz(c); ++i)
        cout << c[i];
    return 0;
#endif
    int T;
    cin >> T;
    while (T--)
        solve();
}