#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

#define all(x) x.begin(), x.end()
#define tail(x) x.begin() + 1, x.end()

template<typename T>
using V = vector<T>;

using ll = long long;

struct re {int l, r;};
struct idcmpl
{
    const V<re> &res;
    bool operator()(int a, int b) const
    {
        return res[a].l < res[b].l;
    }
};
struct idcmpr
{
    const V<re> &res;
    bool operator()(int a, int b) const
    {
        return res[a].r < res[b].r;
    }
};

void solve()
{
    int n, f;
    cin >> n >> f;
    V<re> res(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> res[i].l >> res[i].r;
    res[0].l = 0, res[0].r = f;
    V<int> a(n + 1);
    iota(all(a), 0);
    sort(tail(a), idcmpl{res});

    int maxr = 0;
    ll ans = -f;
    V<bool> rec(n + 1);
    for (int i = 0; i <= n; ++i)
    {
        auto [l, r] = res[a[i]];
        ans += r - l;
        if (maxr < l)
            ans += l - maxr;
        if (r > maxr)
        {
            rec[a[i]] = true;
            maxr = r;
        }
    }
    cout << ans << '\n';
    for (int i = 1; i <= n; ++i)
        if (rec[a[i]])
            cout << a[i] << ' ';
    sort(tail(a), idcmpr{res});
    for (int i = n; i >= 1; --i)
        if (!rec[a[i]])
            cout << a[i] << ' ';
    cout << '\n';
}

int main()
{
    int T;
    cin >> T;
    while (T--)
        solve();
}