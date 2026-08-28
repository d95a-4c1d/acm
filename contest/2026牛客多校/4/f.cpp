#include <climits>
#include <vector>
#include <iostream>
#include <algorithm>
#define int long long
using namespace std;

struct Tree
{
    using T = signed;
    static constexpr T unit = INT_MIN;
    T f(T a, T b) { return max(a, b); } // (any associative fn)
    vector<T> s;
    int n;
    Tree(int n = 0, T def = unit) : s(2 * n, def), n(n) {}
    void update(int pos, T val)
    {
        for (pos += n, s[pos] = f(val, s[pos]); pos >>= 1;)
            s[pos] = f(s[pos * 2], s[pos * 2 + 1]);
    }
    T query(int b, int e)
    { // query [b, e)
        T ra = unit, rb = unit;
        for (b += n, e += n; b < e; b >>= 1, e >>= 1)
        {
            if (b & 1)
                ra = f(ra, s[b++]);
            if (e & 1)
                rb = f(s[--e], rb);
        }
        return f(ra, rb);
    }
};

signed main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1), tb;
    vector<int> ans(q + 1);
    vector<vector<pair<int, int>>> ql(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    tb = a;
    sort(tb.begin(), tb.end());
    auto tbend = unique(tb.begin(), tb.end());

    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        cin >> l >> r;
        ql[r].push_back(make_pair(l, i));
    }

    Tree near[64];
    for (int i = 1; i < 64; ++i)
        near[i] = Tree(tbend - tb.begin());

    for (int i = 1; i <= n; ++i)
    {
        int l = (a[i] + 2) / 3, r = a[i] / 2;
        int b = lower_bound(tb.begin(), tbend, l) - tb.begin();
        int e = upper_bound(tb.begin(), tbend, r) - tb.begin();
        int pos = lower_bound(tb.begin(), tbend, a[i]) - tb.begin();

        if (b < e)
            for (int j = 63; j >= 2; --j)
                near[j].update(pos, near[j - 1].query(b, e));
        near[1].update(pos, i);

        int tmp[64];
        for (int j = 63; j >= 1; --j)
            tmp[j] = near[j].query(0, tbend - tb.begin());
        for (int k = 0; k < ql[i].size(); ++k)
            for (int j = 63; j >= 1; --j)
                if (ql[i][k].first <= tmp[j])
                {
                    ans[ql[i][k].second] = j;
                    break;
                }
    }

    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}