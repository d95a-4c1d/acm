#include <climits>
#include <iostream>
#include <algorithm>
using namespace std;
#define int long long

struct re
{
    int l, r, x;
};

bool cmpl(const re &lhs, const re &rhs)
{
    if (lhs.l != rhs.l)
        return lhs.l < rhs.l;
    if (lhs.r != rhs.r)
        return lhs.r < rhs.r;
    return lhs.x < rhs.x;
}

bool cmpr(const re &lhs, const re &rhs)
{
    if (lhs.r != rhs.r)
        return lhs.r < rhs.r;
    if (lhs.l != rhs.l)
        return lhs.l < rhs.l;
    return lhs.x < rhs.x;
}

bool cmpless(const re &lhs, const re &rhs)
{
    return lhs.r
}

struct Judge
{
    int n;
    vector<int> &t, &x;

    bool check(int lim)
    {
        vector<re> res(n + 1);
        for (int i = 1; i <= n; ++i)
        {
            res[i] = re{t[i] - x[i], t[i] + lim - x[i]};
        }
    }

    Judge(int n, vector<int> &t, vector<int> &x) : n(n), t(t), x(x) {}
};

signed main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        vector<int> t(n + 1), x(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> t[i];
        for (int i = 1; i <= n; ++i)
            cin >> x[i];

        Judge jdg(n, t, x);
        int l = 1, r = INT_MAX;
        while (l < r)
        {
            int mid = (l + r + 1) / 2;
            if (jdg.check(mid))
                l = mid;
            else
                r = mid - 1;
        }
        cout << l << '\n';
    }
}