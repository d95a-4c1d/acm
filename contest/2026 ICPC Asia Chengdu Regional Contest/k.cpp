#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;
#define int long long

const int INF = 0x3f3f3f3f3f3f3f3f;

#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

struct re
{
    int l, r;
    bool empty(void)
    {
        return l > r;
    }
    friend bool operator<(const re &lhs, const re &rhs)
    {
        if (lhs.l != rhs.l)
            return lhs.l < rhs.l;
        return lhs.r < rhs.r;
    }
};

re crss(re a, re b)
{
    return {max(a.l, b.l), min(a.r, b.r)};
}

re mygr(re a, re b)
{
    return {min(a.l, b.l), max(a.r, b.r)};
}

V<re> flat(V<re> rs)
{
    erase_if(rs, [](auto x)
             { return x.empty(); });
    if (rs.empty())
        return V<re>();
    sort(all(rs));
    re cur = rs[0];
    V<re> ans;
    for (int i = 1; i < sz(rs); ++i)
    {
        if (!crss(rs[i], cur).empty())
            cur = mygr(cur, rs[i]);
        else
            ans.push_back(cur), cur = rs[i];
    }
    ans.push_back(cur);
    return ans;
}

V<re> trans(const V<re> &pres, re lim, int l)
{
    V<re> ans;
    for (const auto &pre : pres)
    {
        ans.push_back(crss(re{-INF, pre.r - l}, lim));
        ans.push_back(crss(re{pre.l + l, +INF}, lim));
    }
    return flat(ans);
}

bool check(int n, const V<int> &a, const V<int> &l, int mid)
{
    V<re> cur(1, {a[1] - mid, a[1] + mid});
    for (int i = 2; i <= n; ++i)
    {
        re lim = {a[i] - mid, a[i] + mid};
        cur = trans(cur, lim, l[i]);
    }
    return !cur.empty();
}

void solve(void)
{
    int n;
    cin >> n;
    V<int> a(n + 1), L(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
        cin >> L[i];
    int l = 0, r = INF;
    while (l < r)
    {
        int mid = midpoint(l, r);
        if (check(n, a, L, mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l << '\n';
}

signed main(void)
{
    int T;
    cin >> T;
    while (T--)
        solve();
}